#include "rotatedbutton.h"
#include <QStyleOptionButton>

RotatedButton::RotatedButton(QWidget *parent)
    : QPushButton(parent)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setFlat(true);
}

void RotatedButton::setRotation(double angle)
{
    m_rotation = angle;
    update();
}

double RotatedButton::rotation() const
{
    return m_rotation;
}

void RotatedButton::setButtonIcon(const QString &iconPath, const QSize &size)
{
    QPixmap pix(iconPath);
    m_iconPixmap = pix.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    update();
}

void RotatedButton::setButtonColor(const QColor &color)
{
    m_buttonColor = color;
    update();
}

void RotatedButton::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    // Перемещаем центр координат в центр кнопки
    painter.translate(width() / 2.0, height() / 2.0);

    // Поворачиваем
    painter.rotate(m_rotation);

    // Рисуем относительно центра
    QRectF rect(-width() / 2.0, -height() / 2.0, width(), height());

    // Фон кнопки
    QColor bgColor = m_buttonColor;
    if (m_pressed) {
        bgColor = bgColor.darker(130);
    } else if (underMouse()) {
        bgColor = bgColor.lighter(110);
    }

    painter.setBrush(bgColor);
    painter.setPen(QPen(bgColor.darker(150), 2));
    painter.drawRoundedRect(rect.adjusted(2, 2, -2, -2), 8, 8);

    // Иконка
    if (!m_iconPixmap.isNull()) {
        QPointF iconPos(-m_iconPixmap.width() / 2.0, -m_iconPixmap.height() / 2.0);
        painter.drawPixmap(iconPos, m_iconPixmap);
    }

    // Текст (если есть)
    if (!text().isEmpty()) {
        painter.setPen(Qt::white);
        painter.drawText(rect, Qt::AlignCenter, text());
    }
}

void RotatedButton::mousePressEvent(QMouseEvent *event)
{
    m_pressed = true;
    update();
    QPushButton::mousePressEvent(event);
}

void RotatedButton::mouseReleaseEvent(QMouseEvent *event)
{
    m_pressed = false;
    update();
    QPushButton::mouseReleaseEvent(event);
}
