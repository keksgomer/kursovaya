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

BOOL ReadStdIn(const char *pOutStr, char *pInStr, int pSize)
{
  printf("%s", pOutStr);
  fflush(stdout);
  if (!fgets(pInStr, pSize, stdin)) return FALSE;
  size_t len = strcspn(pInStr, "\n");
  if (pInStr[len] == '\0')
  {
    int ch = getchar();
    if (ch != '\n' && ch != EOF)
    {
      while (ch != '\n' && ch != EOF) ch = getchar();
      printf("Слишком длинная строка.\n");
      return FALSE;
    }
  }
  pInStr[len] = '\0';
  if (strspn(pInStr," \t\r") == len)
  {
    printf("Поле не может быть пустым.\n");
    return FALSE;
  }
  return TRUE;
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
  while (!feof(stdin) && !ferror(stdin))
  {
	  printf(" 0 - Войти\n 1 - Выйти\n");//вывод меню
	  fflush(stdout);
	  if (GetOperation(&op) == TRUE)
	  {
		continue;  
	  }
	  switch (op)
	  {
	    case 0://если операция входа - запрос логина и пароля
		  if (!ReadStdIn("Введите логин: ", log, sizeof(log))) break;
		  if (!ReadStdIn("Введите пароль: ", pass, sizeof(pass))) break;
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
  return -1;
}

/*
инициализация списков
*/
BOOL InitList(void)
{
  if (sizeLists.usetListCnt > 255 || sizeLists.groupListCnt > 255 ||
      sizeLists.gradeListCnt > 65535 || sizeLists.diaryListCnt > 65535) return FALSE;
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
    if (!userList.user || !groupList.group || !gradeList.record || !diaryList.record) return FALSE;
  }
  else
  {//если в файле списков есть данные, то под каждый список выделяем размер: кол-во имеющихся записей + 10
	userList.user = (USER *)malloc((sizeLists.usetListCnt + 10) * sizeof(USER)); 
	userList.cnt = (BYTE)sizeLists.usetListCnt;
	userList.size = 10 + sizeLists.usetListCnt;
	
    groupList.group = (STUD_GROUP *)malloc((sizeLists.groupListCnt + 10) * sizeof(STUD_GROUP));
    groupList.countGroup = (BYTE)sizeLists.groupListCnt;	
	groupList.size = 10 + sizeLists.groupListCnt;
	
	gradeList.record = (GRADE *)malloc((sizeLists.gradeListCnt + 10) * sizeof(GRADE));
	gradeList.cnt = (WORD)sizeLists.gradeListCnt;
	gradeList.size = 10 + sizeLists.gradeListCnt;
	
	diaryList.record = (DIARY *)malloc((sizeLists.diaryListCnt + 10) * sizeof(DIARY));
	diaryList.countRecord = (WORD)sizeLists.diaryListCnt;
	diaryList.size = 10 + sizeLists.diaryListCnt;
  }    
  return userList.user && groupList.group && gradeList.record && diaryList.record;
}

/*
ф-ия чтения списков из файла
*/
BOOL ReadListFromDB(void)
{
  if (db->ReadDB(userList.user, userList.cnt * sizeof(USER)) != userList.cnt * sizeof(USER)) return FALSE;
  if (db->ReadDB(diaryList.record, diaryList.countRecord * sizeof(DIARY)) != diaryList.countRecord * sizeof(DIARY)) return FALSE;
  if (db->ReadDB(groupList.group, groupList.countGroup * sizeof(STUD_GROUP)) != groupList.countGroup * sizeof(STUD_GROUP)) return FALSE;
  if (db->ReadDB(gradeList.record,gradeList.cnt * sizeof(GRADE)) != gradeList.cnt * sizeof(GRADE)) return FALSE;
  // Проверка данных до обращения к строкам и индексам из файла
  if (userList.user[0].role != ADMIN) return FALSE;
  for (int i = 0; i < userList.cnt; ++i)
  {
    USER &u = userList.user[i];
    if (u.role < STUD || u.role > ADMIN || !memchr(u.name,0,sizeof u.name) ||
        !memchr(u.login,0,sizeof u.login) || !memchr(u.pass,0,sizeof u.pass)) return FALSE;
    u.id = (BYTE)i;
  }
  for (int i = 0; i < groupList.countGroup; ++i)
  {
    STUD_GROUP &g = groupList.group[i];
    if (g.cntStud > 30 || !memchr(g.groupName,0,sizeof g.groupName)) return FALSE;
    for (int j = 0; j < g.cntStud; ++j)
      if (g.studID[j] >= userList.cnt || userList.user[g.studID[j]].role != STUD) return FALSE;
  }
  for (int i = 0; i < gradeList.cnt; ++i)
  {
    GRADE &g = gradeList.record[i];
    if (g.studId >= userList.cnt || userList.user[g.studId].role != STUD ||
        g.grade < 1 || g.grade > 5 || !memchr(g.lesson,0,sizeof g.lesson) ||
        !memchr(g.date,0,sizeof g.date)) return FALSE;
  }
  for (int i = 0; i < diaryList.countRecord; ++i)
  {
    DIARY &d = diaryList.record[i];
    if (!memchr(d.groupName,0,sizeof d.groupName) || !memchr(d.lesson,0,sizeof d.lesson) ||
        !memchr(d.date,0,sizeof d.date) || !memchr(d.task,0,sizeof d.task)) return FALSE;
  }
  return TRUE;
}

/*
функция записи списков в файл
*/
BOOL WriteListToDB(void)
{
  if (db->WriteDB(&sizeLists,sizeof(SIZE_LIST),0) != sizeof(SIZE_LIST)) return FALSE;
  if (db->WriteDB(userList.user, userList.cnt * sizeof(USER),1) != userList.cnt * sizeof(USER)) return FALSE;
  if (db->WriteDB(diaryList.record, diaryList.countRecord * sizeof(DIARY),1) != diaryList.countRecord * sizeof(DIARY)) return FALSE;
  if (db->WriteDB(groupList.group, groupList.countGroup * sizeof(STUD_GROUP),1) != groupList.countGroup * sizeof(STUD_GROUP)) return FALSE;
  if (db->WriteDB(gradeList.record,gradeList.cnt * sizeof(GRADE),1) != gradeList.cnt * sizeof(GRADE)) return FALSE;
  return TRUE;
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
    delete db;
    return 1;
  }
  
  int status = 0;
  DWORD bytes = db->ReadDB(&sizeLists,sizeof(SIZE_LIST));
  if ((bytes && (bytes != sizeof(SIZE_LIST) || !sizeLists.usetListCnt)) ||
      !InitList() || (bytes && !ReadListFromDB()))
  {
    printf("Ошибка загрузки БД. Файл не изменен.\n");
    status = 1;
  }
  else if (bytes == 0)
  {//первый запуск программы
	memcpy((VOID *)&userList.user[0],(VOID *)&admin, sizeof(USER));//добавляем админа в список пользователей
	userList.cnt = 1; //кол-во пользователей устанавливаем в 1 
  }
  while (status == 0)
  {
	userID = LogIn(); //получение номера пользователя     
	if (userID == -1)
	{//был выбран пункт меню выхода из программы
      sizeLists.usetListCnt = userList.cnt;//записываем в список размеров все размеры списков
	  sizeLists.groupListCnt = groupList.countGroup;	
	  sizeLists.gradeListCnt = gradeList.cnt;
	  sizeLists.diaryListCnt = diaryList.countRecord;
	  
      if (!WriteListToDB())
      {
        printf("Ошибка записи БД.\n");
        status = 1;
      }
	  break;	
	}
    switch(userList.user[userID].role)
    {//по номеру пользователя определяем роль и выводим соот-щее меню
	  case ADMIN:
        AdminMenu();//меню админа

        break;
	
      case STUD:
        StudMenu((BYTE)userID);//меню студента

       break;
	
      case TECH:
        TechMenu();//меню учителя

       break;	
    }
  
  }
  
  db->CloseDB();
  delete db;
  free(userList.user);
  free(groupList.group);
  free(gradeList.record);
  free(diaryList.record);
  return status;
}