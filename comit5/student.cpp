#include <stdio.h>
#include "admin.h"
#include "student.h"


GRADE_LIST gradeList;//объявления списка оценок
DIARY_LIST diaryList; //объявление списка ДЗ

/*
функция получения названия группы по номеру студента
*/
void GetGroupName(BYTE pStudId, char *pGroupName)
{
  for (int indexGroup = 0; indexGroup < groupList.countGroup; indexGroup++)
  {//идем по списку групп
    for (int indexID = 0; indexID < groupList.group[indexGroup].cntStud; ++indexID)
	{ //идем по списку номеров студентов в группе
	  if (groupList.group[indexGroup].studID[indexID] == pStudId)
	  { //номер студента в группе совпал с номером из параметра
	    strcpy(pGroupName,groupList.group[indexGroup].groupName);
        return;	//завершение поиска 	
	  }
	}
  }	  
}

/*
функция работы с меню студента
*/
void StudMenu(BYTE pStudId)
{
  WORD index;
  int op;  
  DWORD sum = 0;
  DWORD count = 0;
  char groupName[15] = {0};
  printf("Меню студента:\n");
  while(1)
  {	
    printf(" 0 - вывести оценки\n 1 - вывести список домашних заданий\n 2 - выйти\n");//вывод меню
	fflush(stdout);
	if (GetOperation(&op) == TRUE)
	{
	  continue;	
	}
	/*if (scanf("%d",&op) != 1)//чтение операции
	{
		printf("Введено неверное количество параметров для роли\n"); 
        fflush(stdin);		
	}
	fflush(stdin);*/

	 
	 switch (op)
	 {
		case 0:  //выполнение операции вывода оценок студента
          for (index = 0; index < gradeList.cnt; ++index)
          {//идем по всему списку оценок
            if (gradeList.record[index].studId == pStudId)
	        {//номер студента в списке совпал с номером студента из параметра
	          //wprintf(L"Дата:%s, предмет:%s, оценка:%d\n", gradeList.record[index].date, gradeList.record[index].lesson, gradeList.record[index].grade);//вывод данных
			  printf("Дата:");
			  printf("%s, ",gradeList.record[index].date) ;
			  printf("предмет:");
			  printf("%s, ",gradeList.record[index].lesson) ; 
			  printf("оценка:");
			  printf("%d\n",gradeList.record[index].grade);
			  fflush(stdout);
              count++;//подсчет кол-ва оценок
			  sum += gradeList.record[index].grade;//подсчет суммы оценок
	        }
		  }
		  printf("Средний бал = %f\n", (sum * 1.0) / (count * 1.0));//вывод среднего балла
		  fflush(stdout);
		  break;
		
		case 1://выполнение операции вывода домашних заданий
		  GetGroupName(pStudId,groupName);//определяем в какой группе числится интересующий нас студент
		  if (groupName == NULL)
		  {//ничего не нашлось
			printf("невозможно вывести домашние задания: студент не принадлежит никакой группе\n"); 
            fflush(stdout);			
		  }
		  else
		  {//группа студента нашлась
	        //printf("group = %s %d\n",groupName, pStudId);
			for (index = 0; index < diaryList.countRecord; ++index)
			{//идем по списку домашних заданий
			  if (strcmp(groupName,diaryList.record[index].groupName) == 0)
			  {//нашлось дз для группы
			    //wprintf(L"Предмет - %s, домашнее задание - %s, дата - %s\n", diaryList.record[index].lesson, diaryList.record[index].task, diaryList.record[index].date);//вывод данных
				printf("Предмет - ");
				printf("%s, ", diaryList.record[index].lesson);
				printf("домашнее задание - ");
				printf("%s, ", diaryList.record[index].task); 
				printf("дата - ");
				printf("%s\n", diaryList.record[index].date);
				fflush(stdout);
          	  }
			}				
		  }
		  break;
		  
		case 2://выполнение операции выхода из меню студента
		  return;
	 }
  }  
}
