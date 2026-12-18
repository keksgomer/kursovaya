#include <stdio.h>
#include "admin.h"
#include "student.h"

static int GetStudID(CHAR *pName)
{
  BYTE index;
  for (index = 0; index < userList.cnt; ++index)
  {
    if ((strcmp(userList.user[index].name,pName) == 0) && (userList.user[index].role == STUD ))
	{
	  return index;	
	}
  }	

  return -1;  
}


void TechMenu(void)
{
  int op;
  char name[15];
  char less[15];
  char date[15];
  char task[50];
  BYTE grade;
  int index;
  int id;
  while(1)
  {
     printf(" 0 - add grade\n 1 - add home work\n 2 - change grade\n 3 - change home work\n 4 - exit\n");
	 scanf("%d",&op);
	 
	 switch (op)
	 {
		case 0:
          printf("input stud name, lesson, grade, date\n");
		  scanf("%s %s %d %s", name, less, (int *)&grade, date);
		  id = GetStudID(name);
		  if (id == -1)
		  {
			printf("no added: wrong user name\n");  
		  }
		  else
		  {
			gradeList.record[gradeList.cnt].studId = id;
			strcpy(gradeList.record[gradeList.cnt].lesson, less);
			gradeList.record[gradeList.cnt].grade = grade;
			strcpy(gradeList.record[gradeList.cnt].date, date);
            gradeList.cnt++;
			printf("added\n");
		  }
		  //getch();
          break;
		case 1:
		  printf("input group, lesson, task, date\n");
          scanf("%s %s %s %s", name, less, task, date);
		  strcpy(diaryList.record[diaryList.countRecord].groupName, name);
		  strcpy(diaryList.record[diaryList.countRecord].lesson, less);
		  strcpy(diaryList.record[diaryList.countRecord].task, task);
		  strcpy(diaryList.record[diaryList.countRecord].date, date);
		  diaryList.countRecord++;
		  printf("added");
          break;
        case 2:
          printf("input number change record:\n");
		  scanf("%d",&index);
		  if (index > gradeList.cnt)
		  {
			printf("wrong number\n");
            break;			
		  }
		  printf("source str:%s %s %d %s\n input new str: ",userList.user[gradeList.record[index].studId].name, gradeList.record[index].lesson, gradeList.record[index].grade, gradeList.record[index].date);
		  scanf("%s %s %d %s", name, less, (int *)&grade, date);
		  id = GetStudID(name);
		  if (id == -1)
		  {
			printf("no change: wrong name\n");  
		  }
		  else
		  {
			gradeList.record[index].studId = id;
			strcpy(gradeList.record[index].lesson, less);
			gradeList.record[index].grade = grade;
			strcpy(gradeList.record[index].date, date);
            printf("changed\n");
		  }
          break;
		case 3:
          
		  break;
        case 4:
          return;		
	 }
  }	  
}
