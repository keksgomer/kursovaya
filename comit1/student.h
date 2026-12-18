/*#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>*/
#include <windows.h>


struct GRADE
{
  BYTE studId  = 0;
  char lesson[15]  = {0};
  BYTE grade  = 0;
  char date[15]  = {0};  
} ;

struct GRADE_LIST
{
  GRADE record[1000];
  WORD cnt = 0;
};

struct  DIARY
{
  char groupName[15] = {0};
  char lesson[15]= {0};
  char date[15] = {0};
  char task[50] = {0};
};

struct DIARY_LIST
{
  DIARY record[255];
  WORD countRecord = 0;  
};

extern DIARY_LIST diaryList; 
extern GRADE_LIST gradeList;
extern void StudMenu(BYTE pId);


