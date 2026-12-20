#include <stdio.h>
//#include <iostream>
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
  while(1)
  {
     wprintf(L" 0 - добавить оценку\n 1 - добавить домашнее задание\n 2 - изменить оценку\n 3 - изменить домашнее задание\n 4 - выйти\n");//вывод меню учителя
	 scanf("%d",&op);//чтение номера операции
	 
	 switch (op)
	 {
		case 0://добавление оценки
          /*wprintf(L"Введите через пробел имя студента, предмет, оценку и дату\n");
		  scanf("%s %s %d %s", name, less, (int *)&grade, date);*///чтение данных
		  ReadStdIn((WCHAR *)L"Введите имя студента: ", name, 15);
	      ReadStdIn((WCHAR *)L"Введите предмет: ", less, 15);
		  ReadStdIn((WCHAR *)L"Введите дату: ", date, 15);
	      wprintf(L"Введите оценку: ");
		  scanf("%d", (int *)&grade);
		  fflush(stdout);
		  fflush(stdin);
		  id = GetStudID(name);//получение номера студента по имени
		  if (id == -1)
		  {//студент с именем name не был найден в списке пользователей
			wprintf(L"студент с указанным именем не был найден\n");  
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
			wprintf(L"Данные были добавлены\n");
			fflush(stdout);
		  }
		  //getch();
          break;
		case 1:
		  /*wprintf(L"Введите через пробел название группы, предмет, задание, дату\n");
          scanf("%s %s %s %s", name, less, task, date);*///чтение данных
		  ReadStdIn((WCHAR *)L"Введите название группы: ", name, 15);
	      ReadStdIn((WCHAR *)L"Введите предмет: ", less, 15);
		  ReadStdIn((WCHAR *)L"Введите задание: ", task, 15);
		  ReadStdIn((WCHAR *)L"Введите дату: ", date, 15);
		  //чтение данных
		  /*std::wcout << L"введите группу:";
		  std::getline(std::cin,(std::string)name);
		  std::wcout << L"введите предмет:";
		  std::getline(std::cin,(std::string)less);
          std::wcout << L"введите домашнее задание:";
		  std::getline(std::cin,(std::string)task);
          std::wcout << L"введите дату:";
		  std::getline(std::cin,(std::string)date);*/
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
		  wprintf(L"Данные добавлены\n");
		  fflush(stdout);
          break;
        case 2:
          wprintf(L"для редактирования введите номер записи в списке оценок :\n");
		  fflush(stdout);
		  scanf("%d",&index);//чтение номера записи
		  fflush(stdin);
		  if (index > gradeList.cnt)
		  {//номер записи превышает кол-во
			wprintf(L"Неверный номер записи\n");
            break;			
		  }
		  /*wprintf(L"исходная запись:%s %s %d %s\n введите новые данные: ",userList.user[gradeList.record[index].studId].name, gradeList.record[index].lesson, gradeList.record[index].grade, gradeList.record[index].date);
		  scanf("%s %s %d %s", name, less, (int *)&grade, date);*///чтение новых данных
		  wprintf(L"исходная запись: ");
		  printf("%s %s %d %s \n",userList.user[gradeList.record[index].studId].name, gradeList.record[index].lesson, gradeList.record[index].grade, gradeList.record[index].date);
		  wprintf(L"введите новые данные \n");
		  fflush(stdout);
		  ReadStdIn((WCHAR *)L"Введите имя студента: ", name, 15);
	      ReadStdIn((WCHAR *)L"Введите предмет: ", less, 15);
		  ReadStdIn((WCHAR *)L"Введите дату: ", date, 15);
	      wprintf(L"Введите оценку");
		  fflush(stdout);
		  scanf("%d", (int *)&grade);
		  fflush(stdin);
		  id = GetStudID(name);//получение номера студента по имени
		  if (id == -1)
		  {//студент не нашелся
			wprintf(L"изменения не были внесены: студент с указанным именем не нашелся\n");  
		  }
		  else
		  {//студент нашелся, вносим новые данные
			gradeList.record[index].studId = id;
			strcpy(gradeList.record[index].lesson, less);
			gradeList.record[index].grade = grade;
			strcpy(gradeList.record[index].date, date);
            wprintf(L"Запись была изменена\n");
			fflush(stdout);
		  }
          break;
		case 3:
          
		  break;
        case 4:
          return;		
	 }
  }	  
}
