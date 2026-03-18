// Security&ActuatorManagement[SAM]
// Режим «аварийное отключение» одним тумблером (для безопасности на стенде)

#ifndef SAM6_EMERGSHUTDOWN_H
#define SAM6_EMERGSHUTDOWN_H

// Коды состояния
#define SAM6_OK     0
#define SAM6_ERROR  1

// Состояния аварийного отключения
#define EMERG_OFF  0  // Нормальная работа
#define EMERG_ON   1  // Аварийное отключение активно

// Прототипы функций
int SAM6_Init();
int SAM6_CheckEmergencySwitch(int* state);
int SAM6_GetEmergencyState();
int SAM6_ActivateEmergencyShutdown();
int SAM6_ResetEmergencyShutdown();
int SAM6_StopEngine();
int SAM6_StopFuelSupply();
int SAM6_CAN_Send(int id, char* data, int len);
int SAM6_CAN_Receive(int* id, char* data, int* len);

#endif
