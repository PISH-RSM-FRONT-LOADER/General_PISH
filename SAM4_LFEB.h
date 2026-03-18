// Security&ActuatorManagement[SAM]
// SAM4_LowFuelEngineBlocking
// Блокировка ДВС при низком уровне топлива/ОЖ

#ifndef SAM4_LFEB_H
#define SAM4_LFEB_H

// Коды состояния
#define SAM4_OK     0
#define SAM4_ERROR  1

// Состояния блокировки
#define ENGINE_UNLOCKED  0
#define ENGINE_BLOCKED   1

// Уровни жидкостей (в процентах)
#define FUEL_LEVEL_MIN  10.0f   // Минимальный уровень топлива
#define COOLANT_LEVEL_MIN  15.0f  // Минимальный уровень ОЖ

// Прототипы функций
int SAM4_Init();
int SAM4_CheckFuelLevel(float* level);
int SAM4_CheckCoolantLevel(float* level);
int SAM4_GetEngineBlockState();
int SAM4_SetEngineBlock(int block);
int SAM4_ProcessProtection();
int SAM4_CAN_Send(int id, char* data, int len);
int SAM4_CAN_Receive(int* id, char* data, int* len);

#endif
