/*#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>*/
#include <windows.h>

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
  USER user[255];
  UINT8 cnt;  
}USER_LIST;

struct STUD_GROUP
{
  BYTE studID[30] = {0};
  char groupName[15] = {0};
  BYTE cntStud = 0;
};

struct GROUP_LIST{
  STUD_GROUP group[55];	
  BYTE countGroup = 0;
};


extern GROUP_LIST groupList;
extern USER_LIST userList;
extern void AdminMenu(void);


