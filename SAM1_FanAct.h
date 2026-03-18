// Security&ActuatorManagement[SAM]
// Драйвер управления муфтой вентилятора охлаждения

#ifndef SAM1_FANACT_H
#define SAM1_FANACT_H

// Коды состояния
#define SAM1_OK     0
#define SAM1_ERROR  1

// Состояния вентилятора
#define FAN_OFF  0
#define FAN_ON   1

// Режимы управления
#define MODE_MANUAL     0
#define MODE_AUTO       1

// Прототипы функций
int SAM1_Init();
int SAM1_SetFan(int state);
int SAM1_GetFan();
int SAM1_SetMode(int mode);
int SAM1_GetCoolantTemp(float* temp);
int SAM1_GetIntakeTemp(float* temp);
int SAM1_GetTransTemp(float* temp);
int SAM1_GetEngineState(int* running);
int SAM1_ProcessAutoControl();
int SAM1_CAN_Send(int id, char* data, int len);
int SAM1_CAN_Receive(int* id, char* data, int* len);

#endif
