#pragma once
#include <windows.h>
#include <cstring>
#include <cstdlib>
#include <string>


enum ROLES : int
{
  STUD = 0,
  TECH,
  ADMIN
};

struct USER
{
  BYTE id;
  CHAR name[20];
  CHAR login[255];
  CHAR pass[255];
  ROLES role;
};

struct USER_LIST
{
  USER *user;//user[255];
  UINT8 cnt;
  DWORD size;
};

struct STUD_GROUP
{
  BYTE studID[30] = {0};
  char groupName[15] = {0};
  BYTE cntStud = 0;
};

struct GROUP_LIST
{
  STUD_GROUP *group;//group[55];
  BYTE countGroup = 0;
  DWORD size;
};


extern GROUP_LIST groupList;
extern USER_LIST userList;
extern void AdminMenu(void);
extern BOOL ReadStdIn(const char *pOutStr, char *pInStr, int pSize);
extern int GetGroupID(const char *pGroupName);
extern void GetGroupName(BYTE pStudId, char *pGroupName);
extern BOOL GetOperation(int *pOp);

// Общие функции ввода и сохранения
enum FIELD_TYPE { TEXT_FIELD, LOGIN_FIELD, PASSWORD_FIELD, ROLE_FIELD, DATE_FIELD };

struct FIELD
{
  const char *prompt;
  char *text;
  int size;
  FIELD_TYPE type = TEXT_FIELD;
};

extern BOOL ReadFields(FIELD fields[], int count);
extern BOOL ReadLogin(const char *pOutStr, char *pInStr, int pSize);
extern BOOL ReadMenu(int *pOp, int back, const char *help);
extern BOOL SameText(const char *a, const char *b);
extern void Trim(char *s);
extern BOOL WriteListToDB(void);
extern BOOL ParseOperation(char *line, int *pOp);
