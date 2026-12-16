#pragma once
#include "reader.hpp"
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

