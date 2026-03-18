// Security&ActuatorManagement[SAM]
// Защита от короткого замыкания на всех 24В выходах

#ifndef SAM5_SHORTCIRCPROTECT_H
#define SAM5_SHORTCIRCPROTECT_H

// Коды состояния
#define SAM5_OK     0
#define SAM5_ERROR  1

// Состояния выходов
#define OUTPUT_NORMAL   0
#define OUTPUT_SHORTED  1

// Количество 24В выходов для защиты
#define NUM_24V_OUTPUTS 8

// Прототипы функций

// Инициализация модуля защиты от короткого замыкания
int SAM5_Init(void);

// Проверка, есть ли короткое замыкание на выходе
int SAM5_CheckOutputShort(int outputNum);

// Получить текущее состояние выхода (NORMAL или SHORTED)
int SAM5_GetOutputState(int outputNum);

// Включить выход (с проверкой защиты)
int SAM5_EnableOutput(int outputNum);

// Отключить выход
int SAM5_DisableOutput(int outputNum);

// Обработать все выходы - проверить на короткие замыкания
void SAM5_ProcessProtection(void);

// Сброс защиты для выхода (после устранения неисправности)
int SAM5_ResetOutput(int outputNum);

// Получить количество активных ошибок
int SAM5_GetFaultCount(void);

// Заглушка CAN отправки - отправка статуса ошибки через CAN
void SAM5_CAN_Send(int outputNum, int state);

// Заглушка CAN приема - получение команд через CAN
void SAM5_CAN_Receive(void);

#endif // SAM5_SHORTCIRCPROTECT_H
