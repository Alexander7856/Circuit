#include "qapplication.h"
#include "qgraphicsscene.h"
#include "qgraphicsview.h"
#include "renderQt.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <QDebug>
#include "reader.hpp"
#include "reader_spice.hpp"
#include <QFileInfo>
#include <QTextStream>
#include "solver.hpp"
#include "output.hpp"

std::string readFileToString(const std::string& filename) {
    QFile file(QString::fromStdString(filename));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "ОШИБКА: Не удалось открыть файл!" << QString::fromStdString(filename);
        return "";
    }
    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    return content.toStdString();
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QGraphicsScene scene;
    QGraphicsView view(&scene);

    QString filepath = QFileInfo(QString::fromStdString(__FILE__)).absolutePath() + "/input.txt";

    std::string text = readFileToString(filepath.toStdString());
    qDebug() << "Текст из файла:" << text;

    Spice_Reader reader;
    auto items = reader.Parse(text);
    int number_nodes = reader.size();
    Circuit C(number_nodes, items);

    int number_sources = count_sources(items);
    auto mat = makemat(items,C.getsize());
    std::vector<double> X = Gauss(mat);

    Qt_Renderer renderer;
    renderer.render(scene,C);

    view.setWindowTitle("Тест отрисовки схемы");
    view.resize(400, 300);
    view.show();
    if (X.empty()){
        qDebug() << "Короткое замыкание!" << '\n';
        return a.exec();
    }
    demo_result(X,number_nodes,number_sources,items);

    return a.exec();
}
