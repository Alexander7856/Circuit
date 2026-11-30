#include "qapplication.h"
#include "render.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <QDebug>
#include "elements.hpp"
#include "reader.hpp"
#include <QFileInfo>
#include <QTextStream>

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
    int number_nodes = 0;
    std::vector<std::shared_ptr<Element>> elements = Design_Reader::Parse(text,number_nodes);
    Circuit C(elements,number_nodes);
    qDebug() << "Количество элементов:" << elements.size();
    qDebug() << "Количество узлов:" << number_nodes;
    Design_Renderer<Element> renderer;
    renderer.render(scene,C);

    view.setWindowTitle("Тест отрисовки схемы");
    view.resize(400, 300);
    view.show();

    return a.exec();
}
