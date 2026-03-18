#ifndef ROTATEDBUTTON_H
#define ROTATEDBUTTON_H

#include <QPushButton>
#include <QPainter>
#include <QMouseEvent>

class RotatedButton : public QPushButton
{
    Q_OBJECT

public:
    explicit RotatedButton(QWidget *parent = nullptr);

    void setRotation(double angle);      // Угол в градусах
    double rotation() const;

    void setButtonIcon(const QString &iconPath, const QSize &size);
    void setButtonColor(const QColor &color);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    double m_rotation = 0.0;
    QPixmap m_iconPixmap;
    QColor m_buttonColor = Qt::gray;
    bool m_pressed = false;
};

#endif // ROTATEDBUTTON_H
