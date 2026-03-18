#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QLabel>
#include <QString>
#include <QComboBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QSlider>
#include "rotatedbutton.h"
#include "verticalswitch.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    // Вспомогательная функция для создания подписи в нижнем правом углу
    QLabel* createTitleLabel(QWidget* WidgetContainer, QString TitleText);

    // Вспомогательная функция для создания цветного контейнера
    QWidget* createCellContainer(const QString &bgColor, int margin = 10);

    // Вспомогательная функция для создания повёрнутой кнопки на джойстике
    RotatedButton* createRotatedButton(
        QWidget *parent,
        const QString &iconPath,
        int x, int y,           // Позиция
        int width, int height,  // Размер
        double rotation,        // Угол поворота
        const QColor &color = QColor("#3498db")
    );

    // Вспомогательная функция для создания кнопки со стрелкой
    QPushButton* createArrowButton(int x, int y, int width, int height, QWidget *parent, const QString &iconPath);

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
