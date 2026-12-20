#include <stdio.h>
#include "admin.h"
#include "student.h"

/*
функция получения номера студента по имени
*/
static int GetStudID(CHAR *pName)
{
  BYTE index;
  for (index = 0; index < userList.cnt; ++index)
  {//идем по списку пользователей
    if ((strcmp(userList.user[index].name,pName) == 0) && (userList.user[index].role == STUD ))
	{//нашли пользователя по роли и по имени
	  return index;//возврат номера 	
	}
  }	

  return -1;//ничего не нашли, возврат -1  
}

/*
меню учителя
*/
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
  int cntGrade;
  int editNum;
  while(1)
  {
     printf(" 0 - добавить оценку\n 1 - добавить домашнее задание\n 2 - изменить оценку\n 3 - изменить домашнее задание\n 4 - выйти\n");//вывод меню учителя
	 fflush(stdout);
	 //scanf("%d",&op);//чтение номера операции
	 if (GetOperation(&op) == TRUE)
	 {
	   continue;	
	 }
	 
	 switch (op)
	 {
		case 0://добавление оценки
          ReadStdIn((char *)"Введите имя студента: ", name, 15);
	      ReadStdIn((char *)"Введите предмет: ", less, 15);
		  ReadStdIn((char *)"Введите дату: ", date, 15);
	      printf("Введите оценку: ");
		  cntGrade = scanf("%d", (int *)&grade);
		  fflush(stdout);
		  fflush(stdin);
		  if ((cntGrade != 1) || (grade < 1) || (grade > 5))
		  {
			printf("произошла ошибка при вводе оценки: неверное значение оценки или превышено количество параметров\n");  
			fflush(stdout);
			//break;  
		  }
		  else
		  {
		    id = GetStudID(name);//получение номера студента по имени
		    if (id == -1)
		    {//студент с именем name не был найден в списке пользователей
			  printf("студент с указанным именем не был найден\n");  
		    }
		    else
		    {//студент нашелся, добавление данных в список оценок
			  gradeList.record[gradeList.cnt].studId = id;
			  strcpy(gradeList.record[gradeList.cnt].lesson, less);
			  gradeList.record[gradeList.cnt].grade = grade;
			  strcpy(gradeList.record[gradeList.cnt].date, date);
              gradeList.cnt++;
			  if (gradeList.cnt == gradeList.size)
			  {//число записей достигло размера
			    gradeList.size += 10;//увеличиваем размер
                gradeList.record = (GRADE *)realloc(gradeList.record,gradeList.size);	//переопределяем память		  
			  }
			  printf("Данные были добавлены\n");
			  fflush(stdout);
		    }
		  }
		  
          break;
		case 1://добавление ДЗ
		  ReadStdIn((char *)"Введите название группы: ", name, 15);
	      ReadStdIn((char *)"Введите предмет: ", less, 15);
		  ReadStdIn((char *)"Введите задание: ", task, 50);
		  ReadStdIn((char *)"Введите дату: ", date, 15);
		  //запись введеных в список домашнего задания
		  strcpy(diaryList.record[diaryList.countRecord].groupName, name);
		  strcpy(diaryList.record[diaryList.countRecord].lesson, less);
		  strcpy(diaryList.record[diaryList.countRecord].task, task);
		  strcpy(diaryList.record[diaryList.countRecord].date, date);
		  diaryList.countRecord++;
		  if (diaryList.countRecord == diaryList.size)
		  {//количество записей достигло размера списка
			diaryList.size += 10;//увеличиваем размер на 10
            diaryList.record = (DIARY *)realloc(diaryList.record, diaryList.size); //переопределяем память  			
		  }
		  printf("Данные добавлены\n");
		  fflush(stdout);
		  fflush(stdin);
          break;
        case 2:
          printf("для редактирования введите номер записи в списке оценок :\n");
		  fflush(stdout);
		  editNum = scanf("%d",&index);//чтение номера записи
		  fflush(stdin);
		  if ((index > gradeList.cnt) || (editNum != 1))
		  {//номер записи превышает кол-во
			printf("Неверный номер записи или введено слишком много параметров\n");
          }
		  else
		  {
		    printf("исходная запись: ");
		    printf("%s %s %d %s \n",userList.user[gradeList.record[index].studId].name, gradeList.record[index].lesson, gradeList.record[index].grade, gradeList.record[index].date);
		    printf("введите новые данные \n");
		    fflush(stdout);
		    ReadStdIn((char *)"Введите имя студента: ", name, 15);
	        ReadStdIn((char *)"Введите предмет: ", less, 15);
		    ReadStdIn((char *)"Введите дату: ", date, 15);
	        printf("Введите оценку");
		    fflush(stdout);
		    cntGrade = scanf("%d", (int *)&grade);
		    fflush(stdin);
		    if ((cntGrade != 1) || (grade < 1) || (grade > 5))
		    {
			  printf("произошла ошибка при вводе оценки: неверное значение оценки или превышено количество параметров\n");  
			  fflush(stdout);
			}
			else
			{
		      id = GetStudID(name);//получение номера студента по имени
		      if (id == -1)
		      {//студент не нашелся
			     printf("изменения не были внесены: студент с указанным именем не нашелся\n");  
		      }
		      else
		      {//студент нашелся, вносим новые данные
			    gradeList.record[index].studId = id;
			    strcpy(gradeList.record[index].lesson, less);
			    gradeList.record[index].grade = grade;
			    strcpy(gradeList.record[index].date, date);
                printf("Запись была изменена\n");
			    fflush(stdout);
		      }
			}
		  }
          break;
		case 3:
          printf("для редактирования введите номер записи в списке домашних заданий :\n");
		  fflush(stdout);
		  editNum = scanf("%d",&index);//чтение номера записи
		  fflush(stdin);
		  if ((index > diaryList.countRecord) || (editNum != 1))
		  {//номер записи превышает кол-во
			printf("Неверный номер записи или введено слишком много параметров\n");
          }
		  else
		  {
			printf("исходная запись: ");
		    printf("%s %s %s %s \n",diaryList.record[index].groupName, diaryList.record[index].lesson, diaryList.record[index].task, diaryList.record[index].date);
		    printf("введите новые данные \n");
		    fflush(stdout);
            ReadStdIn((char *)"Введите название группы: ", name, 15);
	        ReadStdIn((char *)"Введите предмет: ", less, 15);
		    ReadStdIn((char *)"Введите задание: ", task, 50);
		    ReadStdIn((char *)"Введите дату: ", date, 15);
			strcpy(diaryList.record[index].groupName, name);
		    strcpy(diaryList.record[index].lesson, less);
		    strcpy(diaryList.record[index].task, task);
		    strcpy(diaryList.record[index].date, date); 
            printf("Запись была изменена\n");
			fflush(stdout);			
		  }
		  break;
        case 4:
          return;		
	 }
  }	  
}
