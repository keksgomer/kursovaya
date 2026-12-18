/*#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>
#include <windows.h>*/
#include <stdio.h>
#include "admin.h"
#include "student.h"


GRADE_LIST gradeList;
DIARY_LIST diaryList; 


static void GetGroupName(BYTE pId, char *pName)
{
  for (int indexGroup = 0; indexGroup < groupList.countGroup; indexGroup++)
  {
    for (int indexID = 0; indexID < groupList.group[indexGroup].cntStud; ++indexID)
	{
	  if (groupList.group[indexGroup].studID[indexID] == pId)
	  {
	    strcpy(pName,groupList.group[indexGroup].groupName);
        return;		
	  }
	}
  }	  
}

void StudMenu(BYTE pId)
{
  WORD index;
  int op;  
  DWORD sum = 0;
  DWORD count = 0;
  char groupName[15] = {0};
  printf("STUD MENU\n");
  while(1)
  {	
    printf(" 0 - print grade\n 1 - print task\n 2 - exit\n");
	scanf("%d",&op);
	 
	 switch (op)
	 {
		case 0:  
          for (index = 0; index < gradeList.cnt; ++index)
          {
            if (gradeList.record[index].studId == pId)
	        {
	          printf("date:%s, lesson:%s, grade:%d\n", gradeList.record[index].date, gradeList.record[index].lesson, gradeList.record[index].grade);
              count++;
			  sum += gradeList.record[index].grade;
	        }
			printf("SREDNYI BAL = %f\n", (sum * 1.0) / (count * 1.0));
          }
		  break;
		
		case 1:
		  GetGroupName(pId,groupName);
		  if (groupName == NULL)
		  {
			printf("can't print tasks: your student group not found\n");  
		  }
		  else
		  {
			for (index = 0; index < diaryList.countRecord; ++index)
			{
			  if (strcmp(groupName,diaryList.record[index].groupName) == 0)
			  {
			    printf("lesson - %s, task - %s, date - %s\n", diaryList.record[index].lesson, diaryList.record[index].task, diaryList.record[index].date);
          	  }
			}				
		  }
		  break;
		  
		case 2:
		  return;
	 }
  }  
}
