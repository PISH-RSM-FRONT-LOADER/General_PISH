#ifndef VERTICALSWITCH_H
#define VERTICALSWITCH_H

#include <QWidget>
#include <QSlider>
#include <QVBoxLayout>
#include <QLabel>
#include <QApplication>

class VerticalSwitch : public QWidget
{
    Q_OBJECT

public:
    explicit VerticalSwitch(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setFixedSize(60, 100);  // общий размер виджета

        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->setContentsMargins(10, 10, 10, 10);
        layout->setSpacing(8);

        // Метки сверху и снизу
        QLabel *offLabel = new QLabel("ВЫКЛ");
        offLabel->setAlignment(Qt::AlignCenter);
        offLabel->setStyleSheet("color: #888; font-size: 12px;");

        QLabel *onLabel = new QLabel("ВКЛ");
        onLabel->setAlignment(Qt::AlignCenter);
        onLabel->setStyleSheet("color: #888; font-size: 12px;");

        // Основной слайдер — наш "switch"
        switchSlider = new QSlider(Qt::Vertical, this);
        switchSlider->setRange(0, 1);
        switchSlider->setValue(0);                    // изначально выключен
        switchSlider->setPageStep(1);
        switchSlider->setSingleStep(1);
        switchSlider->setTickPosition(QSlider::NoTicks);

        // Ключевой стиль — делает слайдер похожим на вертикальный toggle switch
        switchSlider->setStyleSheet(R"(
            QSlider::groove:vertical {
                background: #ccc;
                border-radius: 20px;
                width: 40px;
                height: 80px;
            }

            QSlider::handle:vertical {
                background: white;
                border: 3px solid #aaa;
                height: 34px;
                width: 34px;
                margin: -8px -8px;     /* важно: центрирует ручку */
                border-radius: 17px;
                image: none;
            }

            QSlider::handle:vertical:pressed {
                background: #f0f0f0;
            }

            /* Состояние ВКЛ — жёлтая полоса */
            QSlider::sub-page:vertical {
                background: #e39b36;
                border-radius: 20px;
            }

            /* Состояние ВЫКЛ — серая полоса (по умолчанию groove) */
            QSlider::add-page:vertical {
                background: #171615;
                border-radius: 20px;
            }
        )");

        layout->addWidget(onLabel, 0, Qt::AlignCenter);   // ON сверху
        layout->addWidget(switchSlider);
        layout->addWidget(offLabel, 0, Qt::AlignCenter);  // OFF снизу

        // Сигнал: при изменении значения обновляем внешний вид (опционально)
        connect(switchSlider, &QSlider::valueChanged, this, &VerticalSwitch::onValueChanged);
    }

    bool isChecked() const { return switchSlider->value() == 1; }
    void setChecked(bool checked) { switchSlider->setValue(checked ? 1 : 0); }

signals:
    void toggled(bool checked);

private slots:
    void onValueChanged(int value)
    {
        emit toggled(value == 1);
    }

private:
    QSlider *switchSlider;
};

#endif // VERTICALSWITCH_H
