#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <windows.h>
#include <locale.h>
#include "db.h"
#include "admin.h"
#include "student.h"
#include "teacher.h"

DataBase *db;//указатель на будущий экземпляр

/*
функция получения номера пользователя
*/
int GetUserID(CHAR *pLogin, CHAR *pPass)
{
  BYTE index;
  for (index = 0; index < userList.cnt; ++index)
  {//идем по списку
    if ((strcmp(userList.user[index].login,pLogin) == 0) && (strcmp(userList.user[index].pass,pPass) == 0))
	{//если логин и пароль есть в списке
	  return index;	//возвращаем номер
	}
  }	

  return -1; //ничего не нашлось - возврат -1 
}

/*
функция логирования
*/
int LogIn(void)
{
  int userID;
  char log[255];
  char pass[255];
  int op;
  while(1)
  {
	  wprintf(L" 0 - Войти\n 1 - Выйти\n");//вывод меню
	  scanf("%d",&op);//чтение номера операции
	  switch (op)
	  {
	    case 0://если операция входа - запрос логина и пароля
	      wprintf(L"Введите логин и пароль через пробел:\n");
	      scanf("%s %s", log, pass); //чтение логина и пароля
	      userID = GetUserID(log, pass);//поиск пользователя в списке
	      if (userID != -1)
	      {//номер пользователя был найден - возврат номера
	        return userID;	
	      }
		  break;
		case 1:
		  return -1;//завершение работы программы
	  }  
  }
  return userID;	
}

int main()
{
  setlocale(LC_ALL,"");
  db = new DataBase();//выделение динамической памяти под экземпляр класса
  
  
  int userID;
 
  USER admin = {0,"admin","admin","admin",ADMIN};//учетная запись админа
 
  if (db->getConnection())
  {
    std::wcout << L"БД открыта\n" << std::endl;
  }
  else
  {
	std::wcout << L"не удалось открыть БД. Работа будет завершена\n" << std::endl; 
    return 0;	
  }
  
  if (db->ReadDB(&userList,sizeof(USER_LIST)) == 0)
  {//если при попытке чтениие списка пользователей был получен 0
	memcpy((VOID *)&userList.user[0],(VOID *)&admin, sizeof(USER));//добавляем админа в список пользователей
	userList.cnt = 1; //кол-во пользователей устанавливаем в 1 
  }
  else
  {//удалось прочитать список пользователей
	db->ReadDB(&diaryList,sizeof(DIARY_LIST));//чтение списка ДЗ
    db->ReadDB(&groupList,sizeof(GROUP_LIST));	//чтение списка групп
	db->ReadDB(&gradeList,sizeof(GRADE_LIST));//чтение списка оценок	
  }
  
  while(1)
  {
	userID = LogIn(); //получение номера пользователя     
	if (userID == -1)
	{//был выбран пункт меню выхода из программы
	  db->WriteDB(&userList,sizeof(USER_LIST),0);//сохранение список пользователей
	  db->WriteDB(&diaryList,sizeof(DIARY_LIST),1);//сохранение списка ДЗ
	  db->WriteDB(&groupList,sizeof(GROUP_LIST),1);//сохранение списка групп
	  db->WriteDB(&gradeList,sizeof(GRADE_LIST),1);//сохранение списка оценок	
	  db->CloseDB();//закрытие файла
	  free((void *)db);//освобождение памяти
	  //free((void *)diaryList.record);
	  break;	
	}
    switch(userList.user[userID].role)
    {//по номеру пользователя определяем роль и выводим соот-щее меню
	  case ADMIN:
        AdminMenu();//меню админа

        break;
	
      case STUD:
        StudMenu(userID);//меню студента

       break;
	
      case TECH:
        TechMenu();//меню учителя

       break;	
    }
  
  }
  
  return 0;
}