#include "mainwindow.h"
#include <QScrollArea>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QFont>
#include <QDebug>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->setWindowTitle("Многофункциональный подлокотник, органы управления");
    this->setFixedSize(1920, 1080);
    this->setStyleSheet("QPushButton { border: none; }");

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *Wrap_VBox = new QVBoxLayout();
    QScrollArea *ScrollArea = new QScrollArea();
    QWidget *external_widget = new QWidget();

    // Центрирующий layout
    QHBoxLayout *centeringLayout = new QHBoxLayout(external_widget);
    centeringLayout->setContentsMargins(0, 0, 0, 0);

    QWidget *gridContainer = new QWidget();
    gridContainer->setFixedWidth(1800);

    QGridLayout *GridBox = new QGridLayout(gridContainer);
    GridBox->setSpacing(10); // Отступ между ячейками

    centeringLayout->addWidget(gridContainer, 0, Qt::AlignHCenter);
    centralWidget->setStyleSheet("background-color: #2a2a2a;"); // Тёмный фон для контраста

    //==========================================================================
    //                          ЯЧЕЙКА [0,0-1] - Joystick Top
    //==========================================================================
    QWidget *cellJoystickTop = createCellContainer("#495e7a", 15); // Серо-Синеватый
    QVBoxLayout *layoutJoystickTop = qobject_cast<QVBoxLayout*>(cellJoystickTop->layout());

    QWidget *joystickTopContainer = new QWidget();
    joystickTopContainer->setFixedSize(900, 500);
    joystickTopContainer->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    QVBoxLayout *VBoxJoystickTop = new QVBoxLayout(joystickTopContainer);
    VBoxJoystickTop->setContentsMargins(0, 0, 0, 0);

    QLabel *JoystickTopLabel = new QLabel(joystickTopContainer);
    QString JTopPath = "./imgs/main_joystick_top_2.png";
    QPixmap JTopPng(JTopPath);
    JoystickTopLabel->setPixmap(JTopPng);
    JoystickTopLabel->setScaledContents(true);
    JoystickTopLabel->setAlignment(Qt::AlignCenter);
    JoystickTopLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    VBoxJoystickTop->addWidget(JoystickTopLabel);
    layoutJoystickTop->addWidget(joystickTopContainer, 0, Qt::AlignCenter);

    GridBox->addWidget(cellJoystickTop, 0, 0, 1, 2); // Занимает 2 столбца

    QLabel *JTopTitle = createTitleLabel(cellJoystickTop, "Джойстик основной(сверху)");

    RotatedButton *joyTopBtn1 = createRotatedButton(
        joystickTopContainer,
        "./imgs/white_back_2/A1_3",
        170, 135,        // x, y позиция
        64, 64,         // ширина, высота
        13.0,          // угол поворота
        QColor("#4a5568")  // серый
    );

    RotatedButton *joyTopBtn2 = createRotatedButton(
        joystickTopContainer,
        "./imgs/white_back_2/A1_3",
        142, 232,        // x, y позиция
        64, 64,         // ширина, высота
        13.0,          // угол поворота
        QColor("#4a5568")  // серый
    );

    RotatedButton *joyTopBtn3 = createRotatedButton(
        joystickTopContainer,
        "./imgs/white_back_2/A3_2",
        310, 150,        // x, y позиция
        60, 60,         // ширина, высота
        13.0,          // угол поворота
        QColor("#4a5568")  // серый
    );

    RotatedButton *joyTopBtn4 = createRotatedButton(
        joystickTopContainer,
        "./imgs/white_back_2/A4_2",
        270, 200,        // x, y позиция
        60, 60,         // ширина, высота
        13.0,          // угол поворота
        QColor("#4a5568")  // серый
    );

    RotatedButton *joyTopBtn5 = createRotatedButton(
        joystickTopContainer,
        "./imgs/white_back_2/A5_2",
        330, 225,        // x, y позиция
        60, 60,         // ширина, высота
        13.0,          // угол поворота
        QColor("#4a5568")  // серый
    );

    RotatedButton *joyTopBtn6 = createRotatedButton(
        joystickTopContainer,
        "./imgs/white_back_2/A6_2",
        260, 255,        // x, y позиция
        60, 60,         // ширина, высота
        13.0,          // угол поворота
        QColor("#4a5568")  // серый
    );

    RotatedButton *joyTopBtn7 = createRotatedButton(
        joystickTopContainer,
        "./imgs/white_back_2/A7_2",
        320, 280,        // x, y позиция
        60, 60,         // ширина, высота
        13.0,          // угол поворота
        QColor("#4a5568")  // серый
    );

    RotatedButton *joyTopBtn8 = createRotatedButton(
        joystickTopContainer,
        "./imgs/white_back_2/A8",
        250, 310,        // x, y позиция
        60, 60,         // ширина, высота
        13.0,          // угол поворота
        QColor("#4a5568")  // серый
    );

    RotatedButton *joyTopBtn9 = createRotatedButton(
        joystickTopContainer,
        "./imgs/white_back_2/A9",
        310, 335,        // x, y позиция
        60, 60,         // ширина, высота
        13.0,          // угол поворота
        QColor("#4a5568")  // серый
    );


    QPushButton *JoystickMainButtonUp = createArrowButton(270, 50, 350, 80, cellJoystickTop, "./imgs/arrows/arrow_up");

    QPushButton *JoystickMainButtonDown = createArrowButton(270, 400, 350, 80, cellJoystickTop, "./imgs/arrows/arrow_down");

    //==========================================================================
    //                          ЯЧЕЙКА [0,2] - GridButtons (16 кнопок)
    //==========================================================================
    QWidget *cellButtons = createCellContainer("#4a5568", 10); // Серый
    QVBoxLayout *layoutButtons = qobject_cast<QVBoxLayout*>(cellButtons->layout());

    QGridLayout *GridButtons = new QGridLayout();
    GridButtons->setSpacing(10);

    QStringList buttonsIcons = {
        "./imgs/white_back_2/B1",
        "./imgs/white_back_2/B2_2",
        "./imgs/white_back_2/B3_2",
        "./imgs/white_back_2/B4_2",
        "./imgs/white_back_2/B5",
        "./imgs/white_back/2.3 B6",
        "./imgs/white_back/2.3 B7",
        "./imgs/white_back/2.3 B8",
        "./imgs/white_back_2/B9",
        "./imgs/white_back_2/Group 18_2",
        "./imgs/white_back_2/2.3 B11_2",
        "./imgs/white_back_2/2.3B12_2",
        "./imgs/white_back/2.3 B13",
        "./imgs/white_back/2.3 B14",
        "./imgs/white_back_2/2..3 B15_2",
        "./imgs/white_back/2.3 B16",
    };

    // Массив кнопок для удобства
    QPushButton *buttons[16];

    int iter = 0;
    for (const QString &iconPath : buttonsIcons) {
        buttons[iter] = new QPushButton();
        QIcon buttonIcon(iconPath);
        buttons[iter]->setIcon(buttonIcon);
        buttons[iter]->setIconSize(QSize(64, 64));
        buttons[iter]->setFixedSize(74, 74);
        GridButtons->addWidget(buttons[iter], iter / 2, iter % 2);
        iter++;
    }

    /*for (int i = 0; i < 16; i++) {
        buttons[i] = new QPushButton();
        QIcon buttonIcon("./imgs/white_back/2.3 B6");
        buttons[i]->setIcon(buttonIcon);
        buttons[i]->setIconSize(QSize(64, 64));
        buttons[i]->setFixedSize(74, 74);
        GridButtons->addWidget(buttons[i], i / 2, i % 2);
    }*/

    layoutButtons->addLayout(GridButtons);
    GridBox->addWidget(cellButtons, 0, 2, 2, 1); // Занимает 2 строки

    QLabel *Buttons1Title = createTitleLabel(cellButtons, ("Кнопки управления\n(набор №1)") );

    //==========================================================================
    //                          ЯЧЕЙКА [0,3] - Additional Joystick
    //==========================================================================
    QWidget *cellAddJoystick = createCellContainer("#5c6b73", 15); // Серо-зелёный
    QVBoxLayout *layoutAddJoystick = qobject_cast<QVBoxLayout*>(cellAddJoystick->layout());

    QGridLayout *GridAddJoystick = new QGridLayout();
    int diameter = 70;

    QString circleStyle =
        "QPushButton {"
        "  background-color: #e63946;"
        "  border: 2px solid #1d3557;"
        "  border-radius: " + QString::number(diameter/2) + "px;"
                                          "}";

    QPushButton *button_add_1 = new QPushButton();
    button_add_1->setFixedSize(diameter, diameter);
    button_add_1->setStyleSheet(circleStyle);
    GridAddJoystick->addWidget(button_add_1, 0, 0, 1, 2, Qt::AlignHCenter);

    QPushButton *button_add_2 = new QPushButton();
    button_add_2->setFixedSize(diameter, diameter);
    button_add_2->setStyleSheet(circleStyle);
    GridAddJoystick->addWidget(button_add_2, 1, 0, 1, 1);

    QPushButton *button_add_3 = new QPushButton();
    button_add_3->setFixedSize(diameter, diameter);
    button_add_3->setStyleSheet(circleStyle);
    GridAddJoystick->addWidget(button_add_3, 1, 1, 1, 1);

    layoutAddJoystick->addLayout(GridAddJoystick);
    GridBox->addWidget(cellAddJoystick, 0, 3, 1, 1);

    QLabel *JAddTitle = createTitleLabel(cellAddJoystick, "Дополнительный джойстик");

    QPushButton *JoystickAddButtonUp = createArrowButton(140, 92, 130, 65, cellAddJoystick, "./imgs/arrows/arrow_up");

    QPushButton *JoystickAddButtonDown = createArrowButton(140, 370, 130, 65, cellAddJoystick, "./imgs/arrows/arrow_down");

    QPushButton *JoystickAddButtonLeft = createArrowButton(40, 210, 65, 130, cellAddJoystick, "./imgs/arrows/arrow_left");

    QPushButton *JoystickAddButtonRight = createArrowButton(305, 210, 65, 130, cellAddJoystick, "./imgs/arrows/arrow_right");

    //==========================================================================
    //                          ЯЧЕЙКА [1,0-1] - Joystick Back
    //==========================================================================
    QWidget *cellJoystickBack = createCellContainer("#7790a0", 15); // Серый голубоватый
    QVBoxLayout *layoutJoystickBack = qobject_cast<QVBoxLayout*>(cellJoystickBack->layout());

    QWidget *joystickBackContainer = new QWidget();
    joystickBackContainer->setFixedSize(600, 400);
    joystickBackContainer->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    QVBoxLayout *VBoxJoystickBack = new QVBoxLayout(joystickBackContainer);
    VBoxJoystickBack->setContentsMargins(0, 0, 0, 0);

    QLabel *JoystickBackLabel = new QLabel(joystickBackContainer);
    QString JBackPath = "./imgs/main_joystick_back_2.png";
    QPixmap JBackPng(JBackPath);
    JoystickBackLabel->setPixmap(JBackPng);
    JoystickBackLabel->setScaledContents(true);
    JoystickBackLabel->setAlignment(Qt::AlignCenter);
    JoystickBackLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);

    VBoxJoystickBack->addWidget(JoystickBackLabel);
    layoutJoystickBack->addWidget(joystickBackContainer, 0, Qt::AlignCenter);

    GridBox->addWidget(cellJoystickBack, 1, 0, 1, 2);

    QLabel *JBackTitle = createTitleLabel(cellJoystickBack, "Джойстик основной(сзади)");

    RotatedButton *joyBackBtn1 = createRotatedButton(
        joystickBackContainer,
        "./imgs/white_back_2/Plus",
        226, 148,        // x, y позиция
        50, 50,         // ширина, высота
        -13.5,          // угол поворота
        QColor("#393939")  // серый
    );

    RotatedButton *joyBackBtn2 = createRotatedButton(
        joystickBackContainer,
        "./imgs/white_back_2/Minus",
        274, 137,        // x, y позиция
        50, 50,         // ширина, высота
        -13.5,          // угол поворота
        QColor("#393939")  // серый
    );

    RotatedButton *joyBackBtn3 = createRotatedButton(
        joystickBackContainer,
        "./imgs/white_back_2/A13",
        322, 120,        // x, y позиция
        79, 56,         // ширина, высота
        -13.5,          // угол поворота
        QColor("#393939")  // серый
    );

    //==========================================================================
    //                          ЯЧЕЙКА [1,3] - Main Encoder
    //==========================================================================
    QWidget *cellMainEncoder = createCellContainer("#728087", 10); // Оливковый
    QVBoxLayout *layoutMainEncoder = qobject_cast<QVBoxLayout*>(cellMainEncoder->layout());

    QGridLayout *GridMainEncoder = new QGridLayout();

    QPushButton *button_main_enc_1 = new QPushButton();
    button_main_enc_1->setFixedSize(85, 85);
    button_main_enc_1->setStyleSheet(
        "QPushButton {"
        "  border-radius: 42px;"
        "  background-color: transparent;"
        "  border: 2px solid #555;"
        "}"
        );
    QString main_enc_path = "./imgs/white_back/Group 9.png";
    QPixmap main_enc_pixmap(main_enc_path);
    QPixmap scaledPix = main_enc_pixmap.scaled(85, 85, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    button_main_enc_1->setIcon(QIcon(scaledPix));
    button_main_enc_1->setIconSize(scaledPix.size());
    GridMainEncoder->addWidget(button_main_enc_1, 0, 0, 1, 3, Qt::AlignHCenter);

    QStringList mainEncIcons = {"./imgs/white_back/Group 6", "./imgs/white_back/Group 5", "./imgs/white_back/Group 7"};
    for (int i = 0; i < 3; i++) {
        QPushButton *btn = new QPushButton();
        btn->setIcon(QIcon(mainEncIcons[i]));
        btn->setIconSize(QSize(64, 64));
        btn->setFixedSize(74, 74);
        GridMainEncoder->addWidget(btn, 1, i, 1, 1);
    }

    QSlider *slider_main_encoder = new QSlider(Qt::Vertical);
    slider_main_encoder->setMinimum(0);
    slider_main_encoder->setMaximum(100);
    slider_main_encoder->setValue(0);
    slider_main_encoder->setStyleSheet(R"(
        QSlider::groove:vertical {
            background: #6b6b6b;
        }
        QSlider::handle:vertical {
            background: #211d19;
            width: 50px;
            height: 26px;
            margin: -3px 0;
            border: 2px solid #211d19;
            border-radius: 2px;
        }
    )");
    slider_main_encoder->setFixedSize(50, 180);
    GridMainEncoder->addWidget(slider_main_encoder, 0, 3, 2, 1);

    layoutMainEncoder->addLayout(GridMainEncoder);
    GridBox->addWidget(cellMainEncoder, 1, 3, 1, 1);

    QLabel *MainEncoderTitle = createTitleLabel(cellMainEncoder, "Энкодер основной");

    //==========================================================================
    //                          ЯЧЕЙКА [2-5,0] - Slider Regulator
    //==========================================================================
    QWidget *cellSlider = createCellContainer("#cbc8cb", 15); // Серый посветлее
    QVBoxLayout *layoutSlider = qobject_cast<QVBoxLayout*>(cellSlider->layout());

    QHBoxLayout *SliderHBox = new QHBoxLayout();

    QSlider *slider_reg = new QSlider(Qt::Vertical);
    slider_reg->setMinimum(0);
    slider_reg->setMaximum(100);
    slider_reg->setValue(0);
    slider_reg->setStyleSheet(R"(
        QSlider::groove:vertical {
            background: #6b6b6b;
        }
        QSlider::handle:vertical {
            background: #e39b36;
            width: 90px;
            height: 30px;
            margin: -3px 0;
            border: 2px solid #e39b36;
            border-radius: 2px;
        }
    )");
    slider_reg->setFixedSize(90, 350);
    SliderHBox->addWidget(slider_reg);

    QLabel *RegulatorPercentLabel = new QLabel("0%");
    RegulatorPercentLabel->setStyleSheet("color: white; background: transparent;");
    QFont font;
    font.setPointSize(30);
    RegulatorPercentLabel->setFont(font);
    SliderHBox->addWidget(RegulatorPercentLabel);

    layoutSlider->addLayout(SliderHBox);
    GridBox->addWidget(cellSlider, 2, 0, 4, 1);

    QLabel *SliderTitle = createTitleLabel(cellSlider, "Регулятор ползунковый");

    //==========================================================================
    //                          ЯЧЕЙКА [2-3,1-2] - Kulis Sliders
    //==========================================================================
    QWidget *cellKulis = createCellContainer("#6c6c6c", 15); // Серый потемнее
    QVBoxLayout *layoutKulis = qobject_cast<QVBoxLayout*>(cellKulis->layout());

    QHBoxLayout *GridKulisSliders = new QHBoxLayout();
    GridKulisSliders->setSpacing(30);

    QStringList kulisColors = {"#acce93", "#99bede", "#e1706a", "#9b9b9e", "#f1ec9f", "#eeeeee"};

    for (int i = 0; i < 6; i++) {
        QSlider *slider = new QSlider(Qt::Vertical);
        slider->setMinimum(0);
        slider->setMaximum(100);
        slider->setValue(50);
        slider->setStyleSheet(
            "QSlider::groove:vertical { background: #2a2c2c; }"
            "QSlider::handle:vertical {"
            "  background: #404040;"
            "  width: 50px; height: 26px;"
            "  margin: -3px 0;"
            "  border: 2px solid " + kulisColors[i] + ";"
                               "  border-radius: 2px;"
                               "}"
            );
        slider->setFixedSize(50, 120);
        GridKulisSliders->addWidget(slider);
    }

    layoutKulis->addLayout(GridKulisSliders);
    GridBox->addWidget(cellKulis, 2, 1, 2, 2);

    QLabel *KulisTitle = createTitleLabel(cellKulis, "Переключатели\nкулисные");

    //==========================================================================
    //                          ЯЧЕЙКА [4-5,1-2] - Buttons Second
    //==========================================================================
    QWidget *cellButtons2 = createCellContainer("#b1abab", 10); // Серый
    QVBoxLayout *layoutButtons2 = qobject_cast<QVBoxLayout*>(cellButtons2->layout());

    QHBoxLayout *GridButtons2 = new QHBoxLayout();
    GridButtons2->setSpacing(20);

    QStringList buttons2Icons = {
        "./imgs/white_back/Group 22",
        "./imgs/white_back_2/Group 43",
        "./imgs/white_back/Group 8",
        "./imgs/white_back/Group 10",
        "./imgs/white_back/Group 11"
    };

    for (const QString &iconPath : buttons2Icons) {
        QPushButton *btn = new QPushButton();
        btn->setIcon(QIcon(iconPath));
        btn->setIconSize(QSize(64, 64));
        btn->setFixedSize(74, 74);
        GridButtons2->addWidget(btn);
    }

    layoutButtons2->addLayout(GridButtons2);
    GridBox->addWidget(cellButtons2, 4, 1, 2, 2);

    QLabel *Buttons2Title = createTitleLabel(cellButtons2, "Кнопки управления\n(набор №2)");

    //==========================================================================
    //                          ЯЧЕЙКА [2-3,3] - Add Encoder
    //==========================================================================
    QWidget *cellAddEncoder = createCellContainer("#979797", 10); // Серый посветлее
    QVBoxLayout *layoutAddEncoder = qobject_cast<QVBoxLayout*>(cellAddEncoder->layout());

    QGridLayout *GridAddEncoder = new QGridLayout();

    QPushButton *button_add_enc_1 = new QPushButton();
    button_add_enc_1->setFixedSize(85, 85);
    button_add_enc_1->setStyleSheet(
        "QPushButton {"
        "  border-radius: 42px;"
        "  background-color: transparent;"
        "}"
        );
    QString add_enc_path = "./imgs/white_back/Group 17.png";
    QPixmap add_enc_pixmap(add_enc_path);
    QPixmap add_scaledPix = add_enc_pixmap.scaled(85, 85, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    button_add_enc_1->setIcon(QIcon(add_scaledPix));
    button_add_enc_1->setIconSize(add_scaledPix.size());
    GridAddEncoder->addWidget(button_add_enc_1, 1, 0, 1, 2, Qt::AlignHCenter);

    QStringList addEncIcons = {
        "./imgs/white_back/Group 15", "./imgs/white_back/Group 16",
        "./imgs/white_back/Group 13", "./imgs/white_back/Group 19"
    };
    int addEncPositions[4][2] = {{0,0}, {0,1}, {2,0}, {2,1}};

    for (int i = 0; i < 4; i++) {
        QPushButton *btn = new QPushButton();
        btn->setIcon(QIcon(addEncIcons[i]));
        btn->setIconSize(QSize(64, 64));
        btn->setFixedSize(74, 74);
        GridAddEncoder->addWidget(btn, addEncPositions[i][0], addEncPositions[i][1]);
    }

    QSlider *slider_add_encoder = new QSlider(Qt::Vertical);
    slider_add_encoder->setMinimum(0);
    slider_add_encoder->setMaximum(100);
    slider_add_encoder->setValue(0);
    slider_add_encoder->setStyleSheet(R"(
        QSlider::groove:vertical {
            background: #6b6b6b;
        }
        QSlider::handle:vertical {
            background: #211d19;
            width: 50px;
            height: 26px;
            margin: -3px 0;
            border: 2px solid #211d19;
            border-radius: 2px;
        }
    )");
    slider_add_encoder->setFixedSize(50, 180);
    GridAddEncoder->addWidget(slider_add_encoder, 0, 2, 3, 1);

    layoutAddEncoder->addLayout(GridAddEncoder);
    GridBox->addWidget(cellAddEncoder, 2, 3, 2, 1);

    QLabel *AddEncoderTitle = createTitleLabel(cellAddEncoder, "Энкодер\nдополни-\nтельный");

    //==========================================================================
    //                          ЯЧЕЙКА [4-5,3] - ZNU and VOM
    //==========================================================================
    QWidget *cellZNUandVOM = createCellContainer("#b6bbc2", 10); // Серый посветлее
    QVBoxLayout *layoutZNUandVOM = qobject_cast<QVBoxLayout*>(cellZNUandVOM->layout());

    QGridLayout *GridZNUandVOM = new QGridLayout();

    VerticalSwitch *VOMSwitch1 = new VerticalSwitch();
    VOMSwitch1->setChecked(true);  // можно задать начальное состояние

    QObject::connect(VOMSwitch1, &VerticalSwitch::toggled, [](bool on){
        qDebug() << "Switch is now:" << (on ? "ON" : "OFF");
    });

    VerticalSwitch *VOMSwitch2 = new VerticalSwitch();
    VOMSwitch2->setChecked(true);  // можно задать начальное состояние

    GridZNUandVOM->addWidget(VOMSwitch1, 0, 0, 1, 1, Qt::AlignHCenter);
    GridZNUandVOM->addWidget(VOMSwitch2, 1, 0, 1, 1, Qt::AlignHCenter);

    QSlider *slider_ZNU = new QSlider(Qt::Vertical);
    slider_ZNU->setMinimum(0);
    slider_ZNU->setMaximum(100);
    slider_ZNU->setValue(0);
    slider_ZNU->setStyleSheet(R"(
        QSlider::groove:vertical {
            background: #6b6b6b;
        }
        QSlider::handle:vertical {
            background: #211d19;
            width: 70px;
            height: 26px;
            margin: -3px 0;
            border: 2px solid #211d19;
            border-radius: 2px;
        }
    )");
    slider_ZNU->setFixedSize(70, 200);
    GridZNUandVOM->addWidget(slider_ZNU, 0, 1, 2, 1);

    QLabel *ZNUPercentLabel = new QLabel("0%");
    ZNUPercentLabel->setStyleSheet("color: white; background: transparent;");
    QFont fontZNU;
    fontZNU.setPointSize(30);
    ZNUPercentLabel->setFont(fontZNU);
    QObject::connect(slider_ZNU, &QSlider::valueChanged, ZNUPercentLabel, [ZNUPercentLabel](int value) {
        // Преобразуем число в строку и устанавливаем в Label
        ZNUPercentLabel->setText(QString::number(value) + '%');
    });

    GridZNUandVOM->addWidget(ZNUPercentLabel, 0, 2, 2, 1);

    layoutZNUandVOM->addLayout(GridZNUandVOM);
    GridBox->addWidget(cellZNUandVOM, 4, 3, 2, 1);

    QLabel *ZNUandVOMTitle = createTitleLabel(cellZNUandVOM, "Селектор\nЗНУ и\nтумблеры\nВОМ");


    //==========================================================================
    //                          Настройка GridBox
    //==========================================================================
    GridBox->setColumnMinimumWidth(0, 450);
    GridBox->setColumnMinimumWidth(1, 450);
    GridBox->setColumnMinimumWidth(2, 200);
    GridBox->setColumnMinimumWidth(3, 250);

    GridBox->setColumnStretch(0, 0);
    GridBox->setColumnStretch(1, 0);
    GridBox->setColumnStretch(2, 0);
    GridBox->setColumnStretch(3, 0);

    ScrollArea->setWidgetResizable(true);
    ScrollArea->setWidget(external_widget);

    Wrap_VBox->addWidget(ScrollArea);
    centralWidget->setLayout(Wrap_VBox);
    setCentralWidget(centralWidget);
    Wrap_VBox->setContentsMargins(0, 0, 0, 0);

    GridBox->setRowMinimumHeight(6, 40); // Строка 4 (после всех элементов) высотой 40px
}

MainWindow::~MainWindow()
{
}

// Реализация вспомогательной функции
QWidget* MainWindow::createCellContainer(const QString &bgColor, int margin)
{
    QWidget *container = new QWidget();
    container->setStyleSheet(
        QString("background-color: %1; border-radius: 12px;").arg(bgColor)
        );

    QVBoxLayout *innerLayout = new QVBoxLayout(container);
    innerLayout->setContentsMargins(margin, margin, margin, margin);
    innerLayout->setAlignment(Qt::AlignCenter);

    return container;
}

RotatedButton* MainWindow::createRotatedButton(
    QWidget *parent,
    const QString &iconPath,
    int x, int y,
    int width, int height,
    double rotation,
    const QColor &color)
{
    RotatedButton *btn = new RotatedButton(parent);
    btn->setFixedSize(width, height);
    btn->move(x, y);
    btn->setRotation(rotation);
    btn->setButtonColor(color);

    if (!iconPath.isEmpty()) {
        btn->setButtonIcon(iconPath, QSize(width - 10, height - 10));
    }

    return btn;
}

QPushButton* MainWindow::createArrowButton(int x, int y, int width, int height, QWidget *parent, const QString &iconPath){
    QPushButton *btn = new QPushButton(parent);
    btn->setFixedSize(width, height);
    btn->move(x, y);
    int smaller_side = (width < height ? width : height);
    btn->setStyleSheet(
        "  background-color: rgba(0, 0, 0, 150);"  // полупрозрачный фон для читаемости
        );
    if (!iconPath.isEmpty()) {

        QIcon *icon_tmp = new QIcon(iconPath);

        // Берём базовый размер иконки (обычно самый большой)
        QSize original = icon_tmp->availableSizes().value(0, QSize(512, 512));

        // Масштабируем с сохранением пропорций под размер кнопки минус отступы
        int margin = 3;

        QSize target = QSize(smaller_side - margin, smaller_side - margin);

        QSize scaled = original.scaled(target, Qt::KeepAspectRatio);

        // Создаём временный pixmap нужного размера
        QPixmap pix = icon_tmp->pixmap(scaled, QIcon::Normal, QIcon::On);
        btn->setIcon(QIcon(pix));
        btn->setIconSize(QSize(scaled));

    }

    return btn;
}

QLabel* MainWindow::createTitleLabel(QWidget* widgetContainer, QString titleText)
{
    QLabel *titleLabel = new QLabel(widgetContainer);
    titleLabel->setText(titleText);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "QLabel {"
        "  font: bold 16px 'Arial';"
        "  color: white;"
        "  background-color: rgba(0, 0, 0, 150);"  // полупрозрачный фон для читаемости
        "  padding: 8px;"
        "  border-radius: 6px;"
        "}"
        );
    titleLabel->raise();
    titleLabel->setAttribute(Qt::WA_TransparentForMouseEvents, true); // опционально

    // Отложенное позиционирование — работает всегда
    QTimer::singleShot(0, widgetContainer, [widgetContainer, titleLabel]() {
        titleLabel->adjustSize();
        const int margin = 10;
        int x = widgetContainer->width() - titleLabel->width() - margin;
        int y = widgetContainer->height() - titleLabel->height() - margin;
        titleLabel->move(qMax(margin, x), qMax(margin, y));
        titleLabel->show();
    });

    return titleLabel;
}
