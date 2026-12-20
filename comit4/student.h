/*#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>*/
#include <windows.h>


typedef struct
{
  BYTE studId  = 0;
  char lesson[15]  = {0};
  BYTE grade  = 0;
  char date[15]  = {0};  
} GRADE;

typedef struct
{
  GRADE *record; //record[1000];
  WORD cnt = 0;
  WORD size;
}GRADE_LIST;

typedef struct 
{
  char groupName[15] = {0};
  char lesson[15]= {0};
  char date[15] = {0};
  char task[50] = {0};
}DIARY;

typedef struct 
{
  DIARY *record;//record[255];
  WORD countRecord = 0;  
  WORD size;
}DIARY_LIST;

extern DIARY_LIST diaryList; 
extern GRADE_LIST gradeList;
extern void StudMenu(BYTE pId);


