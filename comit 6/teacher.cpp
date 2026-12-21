#include <stdio.h>
#include "admin.h"
#include "student.h"

/*
функция получения номера студента по имени
*/
static int GetStudID(CHAR *pName)
{
  BYTE index;
  int found = -1;
  for (index = 0; index < userList.cnt; ++index)
  {//идем по списку пользователей
    if ((strcmp(userList.user[index].name,pName) == 0) && (userList.user[index].role == STUD ))
	{//нашли пользователя по роли и по имени
      if (found != -1)
      {
        char login[255];
        if (!ReadStdIn("Имена совпали. Введите логин студента: ",login,sizeof(login))) return -1;
        for (int i = 0; i < userList.cnt; ++i)
          if (userList.user[i].role == STUD && !strcmp(userList.user[i].name,pName) &&
              !strcmp(userList.user[i].login,login)) return i;
        return -1;
      }
      found = index;
	}
  }	

  return found;
}

/*
меню учителя
*/
void TechMenu(void)
{
  int op;
  char name[20], group[15];
  char less[15];
  char date[15];
  char task[50];
  int grade;
  int index;
  int id;
  while (!feof(stdin) && !ferror(stdin))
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
          if (!ReadStdIn("Введите имя студента: ", name, sizeof(name))) break;
	      if (!ReadStdIn("Введите предмет: ", less, sizeof(less))) break;
		  if (!ReadStdIn("Введите дату: ", date, sizeof(date))) break;
	      printf("Введите оценку: ");
          if (GetOperation(&grade) || grade < 1 || grade > 5)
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
              if (gradeList.cnt >= 65535) { printf("Список заполнен.\n"); break; }
              if (gradeList.cnt == gradeList.size)
              {
                  GRADE *tmp = (GRADE *)realloc(gradeList.record, (gradeList.size + 10) * sizeof(GRADE));
                  if (!tmp) { printf("Недостаточно памяти.\n"); break; }
                  gradeList.record = tmp;
                  gradeList.size += 10;
              }
              gradeList.record[gradeList.cnt] = GRADE{};
			  gradeList.record[gradeList.cnt].studId = (BYTE)id;
			  strcpy(gradeList.record[gradeList.cnt].lesson, less);
			  gradeList.record[gradeList.cnt].grade = (BYTE)grade;
			  strcpy(gradeList.record[gradeList.cnt].date, date);
              gradeList.cnt++;
			  printf("Данные были добавлены\n");
			  fflush(stdout);
		    }
		  }
		  
          break;
		case 1://добавление ДЗ
		  if (!ReadStdIn("Введите название группы: ", group, sizeof(group))) break;
          if (GetGroupID(group) < 0) { printf("Группа не найдена.\n"); break; }
	      if (!ReadStdIn("Введите предмет: ", less, sizeof(less))) break;
		  if (!ReadStdIn("Введите задание: ", task, sizeof(task))) break;
		  if (!ReadStdIn("Введите дату: ", date, sizeof(date))) break;
		  //запись введеных в список домашнего задания
          if (diaryList.countRecord >= 65535) { printf("Список заполнен.\n"); break; }
          if (diaryList.countRecord == diaryList.size)
          {
              DIARY *tmp = (DIARY *)realloc(diaryList.record, (diaryList.size + 10) * sizeof(DIARY));
              if (!tmp) { printf("Недостаточно памяти.\n"); break; }
              diaryList.record = tmp;
              diaryList.size += 10;
          }
          diaryList.record[diaryList.countRecord] = DIARY{};
		  strcpy(diaryList.record[diaryList.countRecord].groupName, group);
		  strcpy(diaryList.record[diaryList.countRecord].lesson, less);
		  strcpy(diaryList.record[diaryList.countRecord].task, task);
		  strcpy(diaryList.record[diaryList.countRecord].date, date);
		  diaryList.countRecord++;
		  printf("Данные добавлены\n");
		  fflush(stdout);
		  
          break;
        case 2:
          printf("для редактирования введите номер записи в списке оценок :\n");
		  fflush(stdout);
          if (GetOperation(&index) || index < 0 || index >= gradeList.cnt)
		  {//номер записи превышает кол-во
			printf("Неверный номер записи или введено слишком много параметров\n");
          }
		  else
		  {
		    printf("исходная запись: ");
		    printf("%s %s %d %s \n",userList.user[gradeList.record[index].studId].name, gradeList.record[index].lesson, gradeList.record[index].grade, gradeList.record[index].date);
		    printf("введите новые данные \n");
		    fflush(stdout);
		    if (!ReadStdIn("Введите имя студента: ", name, sizeof(name))) break;
	        if (!ReadStdIn("Введите предмет: ", less, sizeof(less))) break;
		    if (!ReadStdIn("Введите дату: ", date, sizeof(date))) break;
	        printf("Введите оценку");
		    fflush(stdout);
          if (GetOperation(&grade) || grade < 1 || grade > 5)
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
			    gradeList.record[index].studId = (BYTE)id;
			    strcpy(gradeList.record[index].lesson, less);
			    gradeList.record[index].grade = (BYTE)grade;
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
          if (GetOperation(&index) || index < 0 || index >= diaryList.countRecord)
		  {//номер записи превышает кол-во
			printf("Неверный номер записи или введено слишком много параметров\n");
          }
		  else
		  {
			printf("исходная запись: ");
		    printf("%s %s %s %s \n",diaryList.record[index].groupName, diaryList.record[index].lesson, diaryList.record[index].task, diaryList.record[index].date);
		    printf("введите новые данные \n");
		    fflush(stdout);
            if (!ReadStdIn("Введите название группы: ", group, sizeof(group))) break;
          if (GetGroupID(group) < 0) { printf("Группа не найдена.\n"); break; }
	        if (!ReadStdIn("Введите предмет: ", less, sizeof(less))) break;
		    if (!ReadStdIn("Введите задание: ", task, sizeof(task))) break;
		    if (!ReadStdIn("Введите дату: ", date, sizeof(date))) break;
			strcpy(diaryList.record[index].groupName, group);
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
