// Security&ActuatorManagement[SAM]
// SAM4_LowFuelEngineBlocking
// Блокировка ДВС при низком уровне топлива/ОЖ

#include "SAM4_LFEB.h"

static int engineBlocked = ENGINE_UNLOCKED;
static float fuelLevel = 50.0f;
static float coolantLevel = 50.0f;

// Инициализация
int SAM4_Init()
{
    // Инициализация контроллера CAN
    // Установка значений по умолчанию
    engineBlocked = ENGINE_UNLOCKED;
    return SAM4_OK;
}

// Проверка уровня топлива через CAN
int SAM4_CheckFuelLevel(float* level)
{
    // Чтение уровня топлива из CAN
    // Сохранение в указатель level
    *level = fuelLevel;
    return SAM4_OK;
}

// Проверка уровня охлаждающей жидкости через CAN
int SAM4_CheckCoolantLevel(float* level)
{
    // Чтение уровня ОЖ из CAN
    // Сохранение в указатель level
    *level = coolantLevel;
    return SAM4_OK;
}

// Получение текущего состояния блокировки двигателя
int SAM4_GetEngineBlockState()
{
    // Возврат текущего состояния блокировки
    return engineBlocked;
}

// Установка состояния блокировки двигателя (ENGINE_BLOCKED или ENGINE_UNLOCKED)
int SAM4_SetEngineBlock(int block)
{
    // Отправка CAN команды для блокировки/разблокировки двигателя
    // Обновление внутреннего состояния
    engineBlocked = block;
    return SAM4_OK;
}

// Обработка защиты двигателя
int SAM4_ProcessProtection()
{
    // Проверка уровня топлива и ОЖ
    // Блокировать двигатель если топливо < FUEL_LEVEL_MIN или ОЖ < COOLANT_LEVEL_MIN
    // Разблокировать если оба уровня выше минимальных
    if (fuelLevel < FUEL_LEVEL_MIN || coolantLevel < COOLANT_LEVEL_MIN) {
        SAM4_SetEngineBlock(ENGINE_BLOCKED);
    } else {
        SAM4_SetEngineBlock(ENGINE_UNLOCKED);
    }
    return SAM4_OK;
}

// Отправка CAN сообщения
int SAM4_CAN_Send(int id, char* data, int len)
{
    // Отправка CAN сообщения с заданными ID и данными
    // Возврат OK если отправка успешна
    return SAM4_OK;
}

// Получение CAN сообщения (неблокирующий режим)
int SAM4_CAN_Receive(int* id, char* data, int* len)
{
    // Проверка доступности CAN сообщения
    // Сохранение ID, данных и длины
    // Возврат OK если сообщение получено
    return SAM4_ERROR;  // Нет сообщения пока
}
