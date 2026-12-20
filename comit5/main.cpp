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
SIZE_LIST sizeLists = {0,0,0,0};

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

void ReadStdIn(char *pOutStr, char *pInStr, BYTE pSize)
{
  printf(pOutStr);  
  //std::wcout << pOutStr;
  fflush(stdout);
  fflush(stdin);
  fgets(pInStr,pSize,stdin);
  pInStr[strcspn(pInStr, "\n")] = '\0';
  fflush(stdin);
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
	  printf(" 0 - Войти\n 1 - Выйти\n");//вывод меню
	  fflush(stdout);
	  /*if (scanf("%d",&op) != 1)//чтение номера операции
	  {
		printf("введено неверное количество операций\n");  
		fflush(stdout);
	    fflush(stdin); 
        continue;		
	  }
	  
	  fflush(stdout);
	  fflush(stdin);*/
	  if (GetOperation(&op) == TRUE)
	  {
		continue;  
	  }
	  switch (op)
	  {
	    case 0://если операция входа - запрос логина и пароля
	      /*wprintf(L"Введите логин и пароль через пробел:\n");
	      scanf("%s %s", log, pass); *///чтение логина и пароля
		  ReadStdIn((char *)"Введите логин: ", log, 255);
		  ReadStdIn((char *)"Введите пароль: ", pass, 255);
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

/*
инициализация списков
*/
void InitList(void)
{
  if (sizeLists.usetListCnt == 0)
  {	//если файл списков пустой, то выделяем под каждый список 10 записей  
    userList.user = (USER *)malloc(10 * sizeof(USER)); 
	userList.size = 10;
    groupList.group = (STUD_GROUP *)malloc(10 * sizeof(STUD_GROUP));
	groupList.size = 10;
	gradeList.record = (GRADE *)malloc(10 * sizeof(GRADE));
	gradeList.size = 10;
	diaryList.record = (DIARY *)malloc(10 * sizeof(DIARY));
	diaryList.size = 10;
	
	//выделенную память обнуляем
	memset(userList.user,0,(10 * sizeof(USER)));
	memset(groupList.group,0,(10 * sizeof(STUD_GROUP)));
	memset(gradeList.record,0,(10 * sizeof(GRADE)));
	memset(diaryList.record,0,(10 * sizeof(DIARY)));
  }
  else
  {//если в файле списков есть данные, то под каждый список выделяем размер: кол-во имеющихся записей + 10
	userList.user = (USER *)malloc((sizeLists.usetListCnt + 10) * sizeof(USER)); 
	userList.cnt = sizeLists.usetListCnt;
	userList.size = 10 + sizeLists.usetListCnt;
	
    groupList.group = (STUD_GROUP *)malloc((sizeLists.groupListCnt + 10) * sizeof(STUD_GROUP));
    groupList.countGroup = sizeLists.groupListCnt;	
	groupList.size = 10 + sizeLists.groupListCnt;
	
	gradeList.record = (GRADE *)malloc((sizeLists.gradeListCnt + 10) * sizeof(GRADE));
	gradeList.cnt = sizeLists.gradeListCnt;
	gradeList.size = 10 + sizeLists.gradeListCnt;
	
	diaryList.record = (DIARY *)malloc((sizeLists.diaryListCnt + 10) * sizeof(DIARY));
	diaryList.countRecord = sizeLists.diaryListCnt;
	diaryList.size = 10 + sizeLists.diaryListCnt;
  }    
}

/*
ф-ия чтения списков из файла
*/
void ReadListFromDB(void)
{
    db->ReadDB(userList.user, userList.cnt * sizeof(USER));
	db->ReadDB(diaryList.record, diaryList.countRecord * sizeof(DIARY));//чтение списка ДЗ
    db->ReadDB(groupList.group, groupList.countGroup * sizeof(STUD_GROUP));	//чтение списка групп
	db->ReadDB(gradeList.record,gradeList.cnt * sizeof(GRADE));//чтение списка оценок		
}

/*
функция записи списков в файл
*/
void WriteListToDB(void)
{
  db->WriteDB(&sizeLists,sizeof(SIZE_LIST),0);//сохраняем размеры списков
  db->WriteDB(userList.user, userList.cnt * sizeof(USER),1);//сохранение список пользователей
  db->WriteDB(diaryList.record, diaryList.countRecord * sizeof(DIARY),1);//сохранение списка ДЗ
  db->WriteDB(groupList.group, groupList.countGroup * sizeof(STUD_GROUP),1);//сохранение списка групп
  db->WriteDB(gradeList.record,gradeList.cnt * sizeof(GRADE),1);//сохранение списка оценок		
}

int main()
{
  SetConsoleCP(1251);
  SetConsoleOutputCP(1251);
  db = new DataBase();//выделение динамической памяти под экземпляр класса
  
  
  int userID;
 
  USER admin = {0,"admin","admin","admin",ADMIN};//учетная запись админа
 
  if (db->getConnection())
  {
    std::cout << "БД открыта\n" << std::endl;
  }
  else
  {
	std::cout << "не удалось открыть БД. Работа будет завершена\n" << std::endl; 
    return 0;	
  }
  
  if (db->ReadDB(&sizeLists,sizeof(SIZE_LIST)) == 0)//if (db->ReadDB(&userList,sizeof(USER_LIST)) == 0)
  {//если при попытке чтениия размеров всех списков был получен 0, значит это первый запуск программы
	InitList();
	memcpy((VOID *)&userList.user[0],(VOID *)&admin, sizeof(USER));//добавляем админа в список пользователей
	userList.cnt = 1; //кол-во пользователей устанавливаем в 1 
  }
  else
  {//удалось прочитать размеры всех списков
    /*db->ReadDB(&userList,sizeof(USER_LIST));
	db->ReadDB(&diaryList,sizeof(DIARY_LIST));//чтение списка ДЗ
    db->ReadDB(&groupList,sizeof(GROUP_LIST));	//чтение списка групп
	db->ReadDB(&gradeList,sizeof(GRADE_LIST));//чтение списка оценок	
	*/
	InitList();
	ReadListFromDB();
  }
  
  while(1)
  {
	userID = LogIn(); //получение номера пользователя     
	if (userID == -1)
	{//был выбран пункт меню выхода из программы
      sizeLists.usetListCnt = userList.cnt;//записываем в список размеров все размеры списков
	  sizeLists.groupListCnt = groupList.countGroup;	
	  sizeLists.gradeListCnt = gradeList.cnt;
	  sizeLists.diaryListCnt = diaryList.countRecord;
	  
	  WriteListToDB();
      db->CloseDB();//закрытие файла
	  free((void *)db);//освобождение памяти
	  free((void *)userList.user);
	  free((void *)groupList.group);
	  free((void *)gradeList.record);
	  free((void *)diaryList.record);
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