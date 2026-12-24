#pragma once
#include <windows.h>
#include <cstring>
#include <cstdlib>


struct GRADE
{
  BYTE studId  = 0;
  char lesson[15]  = {0};
  BYTE grade  = 0;
  char date[15]  = {0};
};

struct GRADE_LIST
{
  GRADE *record; //record[1000];
  WORD cnt = 0;
  DWORD size;
};

struct DIARY
{
  char groupName[15] = {0};
  char lesson[15]= {0};
  char date[15] = {0};
  char task[50] = {0};
};

struct DIARY_LIST
{
  DIARY *record;//record[255];
  WORD countRecord = 0;
  DWORD size;
};

extern DIARY_LIST diaryList;
extern GRADE_LIST gradeList;
extern void StudMenu(BYTE pId);
