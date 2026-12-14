#pragma once
#include <iostream>
#include <array>
#include <vector>
#include "reader.hpp"
#include <cassert>
#include "elements.hpp"
#include <QDebug>
#include <QString>


void printMatrixQDebug(const std::vector<std::vector<double>>& mat) {
    for (size_t i = 0; i < mat.size(); ++i) {
        QString rowStr = "[ ";
        for (size_t j = 0; j < mat[i].size(); ++j) {
            rowStr += QString("%1 ").arg(mat[i][j], 10, 'f', 4);
        }
        rowStr += "]";

        qDebug().noquote() << rowStr;
    }
}


int count_sources(const std::vector<Parsed_Item>& items){
    int M = 0;
    for (const auto& item : items) {
        if (item.el->type_ == ElementType::Battery || item.el->type_ == ElementType::Inductor) M++;
    }
    return M;
}

// Реализация модифицированного узлового анализа
std::vector<std::vector<double>> makemat(const std::vector<Parsed_Item>& items, const int& circuit_size){
    int N = circuit_size;

    //Подсчёт всех источников ЭДС
    int M = count_sources(items);

    int size = N + M;
    std::vector<std::vector<double>> A(size, std::vector<double>(size+1, 0.0));
    std::vector<double> b(size, 0.0);

    int voltage_source_idx = N;

    for (const auto& item : items) {
        int u = item.from;
        int v = item.to;
        const std::shared_ptr<Element> component = item.el;
        // Если на элементе сопротивление, добавляем проводимости
        if (component->type_ == ElementType::Resistor || component->type_ == ElementType::Bulb) {
            double y = component->conductance();
            A[u][u] += y;
            A[v][v] += y;
            A[u][v] -= y;
            A[v][u] -= y;
        }
        // Минус для узла из которого вытекает, плюс для того, в который втекает. Вместе с
        // предыдущим действием, это просто первое правило Кирхгофа
        else if (component->type_ == ElementType::Source) {
            double I = component->current_source();
            b[u] -= I;
            b[v] += I;
        }
        // У батареи нет сопротивления, закон Ома не применим, второе правило Кирхгофа напрямую не выписать.
        // Однако, если u и v связаны через батарею, для них выполнено phi_u - phi_v = ЭДС батареи
        // При том неизвестными, которые умножаются на эти элементы матрицы, уже являются токи между u и v
        else if (item.el->type_ == ElementType::Battery || item.el->type_ == ElementType::Inductor) {
            double E = component->voltage();
            A[u][voltage_source_idx] += 1.0;
            A[v][voltage_source_idx] -= 1.0;

            A[voltage_source_idx][u] += 1.0;
            A[voltage_source_idx][v] -= 1.0;
            b[voltage_source_idx] += E;

            voltage_source_idx++;
        }
        // Если компонента - конденсатор, интерпретируем как разрыв цепи
    }
    // Землю обнуляем, т.е. оставим элемент при ней единицей, остальные и справа - ноль
    int ground = 0;
    for (int j = 0; j < size; ++j) A[ground][j] = 0.0;
    for (int i = 0; i < size; ++i) A[i][ground] = 0.0;
    A[ground][ground] = 1.0;
    b[ground] = 0.0;
    for(int i = 0; i < size; i++){
        A[i][size] = b[i];
    }
    return A;
}

void swap_lines(std::vector<std::vector<double>> &mat, int i, int j){
    for(int k = 0; k < mat[0].size(); k++){
        std::swap(mat[i][k], mat[j][k]);
    }
}

int find_nonzero(std::vector<std::vector<double>> &mat, int i){
    if (abs(mat[i][i]) > 1e-16) return i;
    for(int k = i+1; k < mat.size(); k++){
        if (abs(mat[k][i]) > 1e-16){ return k; }
    }
    return -1;
}

void subtract_line(std::vector<std::vector<double>> &mat, int i, int j, double coef){ // subtract j from i
    for(int k = 0; k < mat[0].size(); k++){
        mat[i][k] -= mat[j][k]*coef;
    }
}

void demo_result(const std::vector<double>& X, int N, int M, const std::vector<Parsed_Item>& items) {
    qDebug() << "Потенциалы на узлах:";
    for (int i = 0; i < N; ++i) {
        QString rowStr = QString("V%1 = %2 В").arg(i).arg(X[i], 0, 'f', 6);
        qDebug().noquote() << rowStr;
    }
    qDebug() << "Токи на участках цепи:";

    int i = N;
    for (const auto& item : items) {
        int u = item.from;
        int v = item.to;
        double Y = item.el->conductance();
        QString rowStr;

        if (item.el->type_ == ElementType::Battery || item.el->type_ == ElementType::Inductor) {
            rowStr =  QString("%1 %2--%3: %4 A").arg(QString::fromStdString(item.el->name_)).arg(u).arg(v).arg(X[i], 0, 'f', 6);
            i++;
        }
        else if (item.el->type_ == ElementType::Source){
            rowStr = QString("%1 %2--%3: %4 A").arg(QString::fromStdString(item.el->name_)).arg(u).arg(v).arg(item.el->current_source(), 0, 'f', 6);
        }
        else {
            rowStr = QString("%1 %2--%3: %4 A").arg(QString::fromStdString(item.el->name_)).arg(u).arg(v).arg((X[u] - X[v]) * Y, 0, 'f', 6);
        }

        qDebug().noquote() << rowStr;
    }
}

std::vector<double> Gauss(std::vector<std::vector<double>> &mat){
    if (mat.empty() || mat[0].empty()) {
        return {};
    }
    int N = mat.size();
    std::vector<double> X(N, 0);
    for(int i = 0; i < N; i++){
        int k = find_nonzero(mat,i);

        if (k == -1){
            qDebug() << "Короткое замыкание!" << '\n';
            return {};
        }

        if (k != i) swap_lines(mat,i,k);

        for(int j = i + 1; j < N; j++){
            double coeft = mat[j][i]/mat[i][i];
            subtract_line(mat, j, i, coeft);
        }
    }
    for(int i = N-1; i >= 0; i--){
        for(int j = i-1; j >= 0; j--){
            double coeft = mat[j][i]/mat[i][i];
            subtract_line(mat, j, i, coeft);
        }
    }
    for(int k = 0; k < N; k++){
        X[k] = mat[k][N]/mat[k][k];
    }
    return X;
}


