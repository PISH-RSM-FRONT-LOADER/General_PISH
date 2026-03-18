// Security&ActuatorManagement[SAM]
// Защита от короткого замыкания на всех 24В выходах

#include "SAM5_ShortCircProtect.h"

// Статические переменные для состояний выходов
static int outputStates[NUM_24V_OUTPUTS];      // Текущее состояние каждого выхода
static int outputEnabled[NUM_24V_OUTPUTS];     // Включен ли выход
static int faultCount = 0;                      // Количество активных ошибок

// Инициализация модуля защиты от короткого замыкания
int SAM5_Init(void) {
    // Установить все выходы в нормальное состояние и отключить
    for (int i = 0; i < NUM_24V_OUTPUTS; i++) {
        outputStates[i] = OUTPUT_NORMAL;
        outputEnabled[i] = 0;  // Отключено по умолчанию
    }
    faultCount = 0;
    
    // TODO: Инициализировать интерфейс CAN для отчетности об ошибках
    
    return SAM5_OK;
}

// Проверка, есть ли короткое замыкание на выходе
int SAM5_CheckOutputShort(int outputNum) {
    // Проверка корректности номера выхода
    if (outputNum < 0 || outputNum >= NUM_24V_OUTPUTS) {
        return SAM5_ERROR;
    }
    
    // TODO: Прочитать датчик тока для этого выхода
    // Если ток > порога (например, 10А), считается коротким замыканием
    // Пока эмулируется чтение с оборудования
    
    return SAM5_OK;
}

// Получить текущее состояние выхода (NORMAL или SHORTED)
int SAM5_GetOutputState(int outputNum) {
    // Проверка корректности номера выхода
    if (outputNum < 0 || outputNum >= NUM_24V_OUTPUTS) {
        return SAM5_ERROR;
    }
    
    return outputStates[outputNum];
}

// Включить выход (с проверкой защиты)
int SAM5_EnableOutput(int outputNum) {
    // Проверка корректности номера выхода
    if (outputNum < 0 || outputNum >= NUM_24V_OUTPUTS) {
        return SAM5_ERROR;
    }
    
    // Проверить выход на короткое замыкание перед включением
    if (outputStates[outputNum] == OUTPUT_SHORTED) {
        // Невозможно включить - присутствует короткое замыкание
        return SAM5_ERROR;
    }
    
    // Включить выход
    outputEnabled[outputNum] = 1;
    
    // TODO: Установить аппаратный сигнал включения выхода
    
    return SAM5_OK;
}

// Отключить выход
int SAM5_DisableOutput(int outputNum) {
    // Проверка корректности номера выхода
    if (outputNum < 0 || outputNum >= NUM_24V_OUTPUTS) {
        return SAM5_ERROR;
    }
    
    // Отключить выход
    outputEnabled[outputNum] = 0;
    
    // TODO: Очистить аппаратный сигнал включения выхода
    
    return SAM5_OK;
}

// Обработать все выходы - проверить на короткие замыкания
void SAM5_ProcessProtection(void) {
    // Проверка каждого выхода на короткое замыкание
    for (int i = 0; i < NUM_24V_OUTPUTS; i++) {
        // Проверять только включенные выходы
        if (outputEnabled[i]) {
            // TODO: Прочитать значение датчика тока
            // Если ток > SHORT_CIRCUIT_THRESHOLD, то:
            // 1. Установить outputStates[i] = OUTPUT_SHORTED
            // 2. Немедленно отключить выход (SAM5_DisableOutput(i))
            // 3. Увеличить счетчик ошибок
            // 4. Отправить сообщение CAN об ошибке
        }
    }
}

// Сброс защиты для выхода (после устранения неисправности)
int SAM5_ResetOutput(int outputNum) {
    // Проверка корректности номера выхода
    if (outputNum < 0 || outputNum >= NUM_24V_OUTPUTS) {
        return SAM5_ERROR;
    }
    
    // Сбросить состояние выхода на нормальное
    if (outputStates[outputNum] == OUTPUT_SHORTED) {
        outputStates[outputNum] = OUTPUT_NORMAL;
        faultCount--;
    }
    
    return SAM5_OK;
}

// Получить количество активных ошибок
int SAM5_GetFaultCount(void) {
    return faultCount;
}

// Заглушка CAN отправки - отправка статуса ошибки через CAN
void SAM5_CAN_Send(int outputNum, int state) {
    // TODO: Реализовать отправку CAN сообщения
    // ID сообщения: сервис отчетности о коротком замыкании
    // Данные: номер выхода и состояние ошибки
    // Это заглушка для демонстрации
}

// Заглушка CAN приема - получение команд через CAN
void SAM5_CAN_Receive(void) {
    // TODO: Реализовать прием CAN сообщений
    // Команды могли бы включать:
    // - Команда сброса ошибки
    // - Команда включения/отключения выхода
    // - Запрос статуса
    // Это заглушка для демонстрации
}
