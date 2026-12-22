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

// При поиске сохраняем исходные номера оценок.
static void ShowGrades(int id, const char *lesson)
{
  int found = 0;
  for (int i = 0; i < gradeList.cnt; ++i)
  {
    GRADE &g = gradeList.record[i];
    if (id >= 0 && g.studId != id) continue;
    if (lesson && strcmp(g.lesson,lesson)) continue;
    USER &u = userList.user[g.studId];
    printf("%d. %s (%s) | %s | %s | %d\n",i,u.name,u.login,g.date,g.lesson,g.grade);
    ++found;
  }
  if (!found) printf("Оценки не найдены.\n");
}

static void ShowTasks()
{
  if (!diaryList.countRecord) printf("Домашних заданий нет.\n");
  for (int i = 0; i < diaryList.countRecord; ++i)
  {
    DIARY &d = diaryList.record[i];
    printf("%d. %s | %s | %s | %s\n",i,d.groupName,d.date,d.lesson,d.task);
  }
}

static BOOL Confirm(const char *question)
{
  int answer;
  printf("%s (1 - да, 0 - нет): ",question);
  if (!GetOperation(&answer) && answer == 1) return TRUE;
  printf("Действие отменено.\n");
  return FALSE;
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
     printf("\n[Главное меню / Преподаватель]\n");
     printf(" 0 - добавить оценку\n 1 - добавить домашнее задание\n"
            " 2 - изменить оценку\n 3 - изменить домашнее задание\n"
            " 5 - все оценки\n 6 - все домашние задания\n"
            " 7 - оценки студента\n 8 - оценки по предмету\n"
            " 9 - удалить оценку\n 10 - удалить домашнее задание\n 4 - выйти\n");
	 fflush(stdout);
	 //scanf("%d",&op);//чтение номера операции
	 if (GetOperation(&op) == TRUE)
	 {
	   continue;	
	 }
	 
	 switch (op)
	 {
		case 0://добавление оценки
          printf("[Преподаватель / Добавление оценки]\n");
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
          printf("[Преподаватель / Добавление задания]\n");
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
          printf("[Преподаватель / Изменение оценки]\n");
          ShowGrades(-1,NULL);
          if (!gradeList.cnt) break;
          printf("Номер оценки: ");
		  fflush(stdout);
          if (GetOperation(&index) || index < 0 || index >= gradeList.cnt)
		  {//номер записи превышает кол-во
            printf("Неверный номер.\n");
          }
		  else
		  {
            printf("Текущая оценка: ");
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
                printf("Новая оценка: %s (%s), %s, %s, %d\n",name,userList.user[id].login,less,date,grade);
                if (!Confirm("Изменить оценку?")) break;
			    gradeList.record[index].studId = (BYTE)id;
			    strcpy(gradeList.record[index].lesson, less);
			    gradeList.record[index].grade = (BYTE)grade;
			    strcpy(gradeList.record[index].date, date);
                printf("Оценка изменена.\n");
			    fflush(stdout);
		      }
			}
		  }
          break;
		case 3:
          printf("[Преподаватель / Изменение задания]\n");
          ShowTasks();
          if (!diaryList.countRecord) break;
          printf("Номер задания: ");
		  fflush(stdout);
          if (GetOperation(&index) || index < 0 || index >= diaryList.countRecord)
		  {//номер записи превышает кол-во
            printf("Неверный номер.\n");
          }
		  else
		  {
            printf("Текущее задание: ");
		    printf("%s %s %s %s \n",diaryList.record[index].groupName, diaryList.record[index].lesson, diaryList.record[index].task, diaryList.record[index].date);
		    printf("введите новые данные \n");
		    fflush(stdout);
            if (!ReadStdIn("Введите название группы: ", group, sizeof(group))) break;
          if (GetGroupID(group) < 0) { printf("Группа не найдена.\n"); break; }
	        if (!ReadStdIn("Введите предмет: ", less, sizeof(less))) break;
		    if (!ReadStdIn("Введите задание: ", task, sizeof(task))) break;
		    if (!ReadStdIn("Введите дату: ", date, sizeof(date))) break;
            printf("Новое задание: %s, %s, %s, %s\n",group,less,date,task);
            if (!Confirm("Изменить задание?")) break;
			strcpy(diaryList.record[index].groupName, group);
		    strcpy(diaryList.record[index].lesson, less);
		    strcpy(diaryList.record[index].task, task);
		    strcpy(diaryList.record[index].date, date); 
            printf("Задание изменено.\n");
			fflush(stdout);			
		  }
		  break;
        case 5:
          printf("[Преподаватель / Все оценки]\n");
          ShowGrades(-1,NULL);
          break;
        case 6:
          printf("[Преподаватель / Все домашние задания]\n");
          ShowTasks();
          break;
        case 7:
          printf("[Преподаватель / Поиск по студенту]\n");
          if (!ReadStdIn("Имя студента: ",name,sizeof(name))) break;
          id = GetStudID(name);
          if (id < 0) printf("Студент не найден.\n");
          else ShowGrades(id,NULL);
          break;
        case 8:
          printf("[Преподаватель / Поиск по предмету]\n");
          if (ReadStdIn("Название предмета: ",less,sizeof(less))) ShowGrades(-1,less);
          break;
        case 9:
        {
          printf("[Преподаватель / Удаление оценки]\n");
          ShowGrades(-1,NULL);
          if (!gradeList.cnt) break;
          printf("Номер оценки: ");
          if (GetOperation(&index) || index < 0 || index >= gradeList.cnt)
          {
            printf("Неверный номер оценки.\n");
            break;
          }
          GRADE &g = gradeList.record[index];
          USER &u = userList.user[g.studId];
          printf("%s (%s), %s, %s, %d\n",u.name,u.login,g.lesson,g.date,g.grade);
          if (!Confirm("Удалить оценку?")) break;
          // Сдвигаем оставшиеся оценки на одно место влево.
          for (int i = index; i + 1 < gradeList.cnt; ++i)
            gradeList.record[i] = gradeList.record[i+1];
          --gradeList.cnt;
          printf("Оценка удалена.\n");
          break;
        }
        case 10:
        {
          printf("[Преподаватель / Удаление задания]\n");
          ShowTasks();
          if (!diaryList.countRecord) break;
          printf("Номер задания: ");
          if (GetOperation(&index) || index < 0 || index >= diaryList.countRecord)
          {
            printf("Неверный номер задания.\n");
            break;
          }
          DIARY &d = diaryList.record[index];
          printf("%s, %s, %s, %s\n",d.groupName,d.lesson,d.date,d.task);
          if (!Confirm("Удалить задание?")) break;
          for (int i = index; i + 1 < diaryList.countRecord; ++i)
            diaryList.record[i] = diaryList.record[i+1];
          --diaryList.countRecord;
          printf("Задание удалено.\n");
          break;
        }
        case 4:
          return;		
	 }
  }	  
}
