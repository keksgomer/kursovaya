/*#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>*/
#include <windows.h>
#include <string>

//#include <filesystem>


typedef enum
{
  STUD = 0,
  TECH,
  ADMIN  
} ROLES;

typedef struct 
{
  BYTE id;
  CHAR name[20];
  CHAR login[255];
  CHAR pass[255];
  ROLES	role;
}USER;

typedef struct
{
  USER *user;//user[255];
  UINT8 cnt; 
  UINT8 size;  
}USER_LIST;

typedef struct
{
  BYTE studID[30] = {0};
  char groupName[15] = {0};
  BYTE cntStud = 0;
}STUD_GROUP;

typedef struct{
  STUD_GROUP *group;//group[55];	
  BYTE countGroup = 0;
  BYTE size;
}GROUP_LIST;


extern GROUP_LIST groupList;
extern USER_LIST userList;
extern void AdminMenu(void);
extern void ReadStdIn(WCHAR *pOutStr, char *pInStr, BYTE pSize);
extern void GetGroupName(BYTE pStudId, char *pGroupName);


