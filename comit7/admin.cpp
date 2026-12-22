#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>
#include <windows.h>
#include "admin.h"
#include <errno.h>
#include <limits.h>

GROUP_LIST groupList;//список групп
USER_LIST userList;//список пользователей


/*
функция определения по логину и роли наличия пользователя в списке пользователей
*/
static BOOL IsUserInList(char *pLogin)
{
  for(int index = 0; index < userList.cnt; ++index)
  {//идем по списку юзеров
    if (strcmp(pLogin, userList.user[index].login) == 0)
	{//есть совпадение логина и роли 
	  return TRUE;	//возврат истины
	}
  }
  return FALSE;//ничего не нашлось - возврат лжи  
}

/*
функция получения номера группы по названию группы
*/
int GetGroupID(const char *pGroupName)
{
  for (int indexGroup = 0; indexGroup < groupList.countGroup; indexGroup++)
  {//идем по списку групп
    if (strcmp(pGroupName,groupList.group[indexGroup].groupName) == 0)
	{//группа нашлась
        return indexGroup;	//возврат номера группы	
	}
  }	
  return -1; //ничего не нашлось - возврат -1 
}

/*
функция чтения операции меню
*/
BOOL GetOperation(int *pOp)
{
  char line[64], *end;
  if (!ReadStdIn("",line,sizeof(line))) return TRUE;
  errno = 0;
  long value = strtol(line,&end,10);
  if (end == line || *end != '\0' || errno == ERANGE || value < INT_MIN || value > INT_MAX)
  {
    printf("Введите целое число.\n");
    return TRUE;
  }
  *pOp = (int)value;
  return FALSE;
}

/*
меню администратора
*/
void AdminMenu(void)
{
  int op, role;
  USER user;
  char group[15];
  int index = 0;
  BOOL groupIs;
  while (!feof(stdin) && !ferror(stdin))
  {
    printf("\n[Главное меню / Администратор]\n");
	printf(" Введите операцию:\n 0 - добавить пользователя,\n 1 - вывести список пользователей\n 2 - добавить группу\n 3 - вывести список групп\n 4 - выйти\n");  
	fflush(stdout);
	if (GetOperation(&op) == TRUE)
	{
	  continue;	
	}
	switch (op)
	{
    case 0://операция добавления пользователя
      printf("[Администратор / Добавление пользователя]\n");
      user = USER{};
	  if (!ReadStdIn("Введите имя пользователя: ", user.name, sizeof(user.name))) break;
	  if (!ReadStdIn("Введите логин пользователя: ", user.login, sizeof(user.login))) break;
	  if (!ReadStdIn("Введите пароль пользователя: ", user.pass, sizeof(user.pass))) break;
	  printf((char *)"Введите роль пользователя (роль 0 - студент, роль 1 - учитель):");
	  fflush(stdout);
	  
      if (GetOperation(&role)) break;
      if (role == STUD || role == TECH)
		{ //номер роли в допустимом диапазоне
          user.role = (ROLES)role;
          if (IsUserInList(user.login))
		  {//пользователь уже есть в списке
			printf("пользователь не был добавлен: пользователь с указанным логином уже существует\n");
			fflush(stdout);
			break;  
		  }
		  if (user.role == 0)
		  {//если добавленный пользователь студент, то надо добавить его в группу
			if (!ReadStdIn("введите имя группы: ", group, sizeof(group))) break;
			index = GetGroupID(group);//получение номера группы по имени
			if (index == -1)
			{
			  printf("группа не найдена\n");
			  fflush(stdout);
              break;			  
			}
            if (groupList.group[index].cntStud >= 30)
            {
              printf("Группа заполнена.\n");
              break;
            }
          }
          if (userList.cnt >= 255) { printf("Список заполнен.\n"); break; }
          if (userList.cnt == userList.size)
          {
              USER *tmp = (USER *)realloc(userList.user, (userList.size + 10) * sizeof(USER));
              if (!tmp) { printf("Недостаточно памяти.\n"); break; }
              userList.user = tmp;
              userList.size += 10;
          }
          user.id = userList.cnt;
		  userList.cnt++;//увеличение кол-ва пользователей
		  memcpy(&userList.user[userList.cnt - 1], &user, sizeof(USER));//добавление добавленного пользователя в список
		  printf("пользователь добавлен\n");
		  fflush(stdout);
          if (user.role == STUD)
          {
			groupList.group[index].studID[groupList.group[index].cntStud] = userList.cnt - 1;//включение номера пользователя в группу
			groupList.group[index].cntStud++;//увеличение кол-ва студентов в группе
						
			printf("студент был добавлен в группу ");
            printf("%s\n", group);
			fflush(stdout);
		  }  
		  
		}
		else
		{
		  printf("пользователь не был добавлен: неверный номер роли, допустимы 0 и 1\n"); 
          fflush(stdout);		  
		}
	  break;
	case 1://вывод списка пользователей
      printf("[Администратор / Пользователи]\n");
	  printf("Роль 0 - студент, 1 - учитель, 2 - администратор\n");
	  fflush(stdout);
	  for (index = 0; index < userList.cnt; ++index)
	  {//идем по списку пользователей
		printf("%d: Имя - ",index);
        printf("%s;",userList.user[index].name); 
        printf("логин - ");		
		printf("%s;",userList.user[index].login);
		printf("роль - ");
		printf("%d\n",userList.user[index].role);
		fflush(stdout);
		/*if (userList.user[index].role == STUD)
		{
		  GetGroupName(index, group);	
		  printf("%s\n",group);	
		}*/
	  }
	  break;
	case 2:
      printf("[Администратор / Добавление группы]\n");
	  //добавление группы 
	  if (!ReadStdIn("введите название группы: ", group, sizeof(group))) break;
	  groupIs = FALSE;//флаг наличия группы
	  for (index = 0; index < groupList.countGroup; ++index)
	  {//идем по списку групп
		if (strcmp(groupList.group[index].groupName,group) == 0)
		{//введеное название группы совпало с названием в списке
          printf("группа с введеным именем уже существует\n");
		  groupIs = TRUE;//признак наличия группы в TRUE
		  break;
		}			
	  }
	  if (groupIs)
	  {//название группы есть, выходим из команды
          groupIs = FALSE;
		  //break;
	  }
	  else
	  {
        if (groupList.countGroup >= 255) { printf("Список заполнен.\n"); break; }
        if (groupList.countGroup == groupList.size)
        {
            STUD_GROUP *tmp = (STUD_GROUP *)realloc(groupList.group, (groupList.size + 10) * sizeof(STUD_GROUP));
            if (!tmp) { printf("Недостаточно памяти.\n"); break; }
            groupList.group = tmp;
            groupList.size += 10;
        }
	    strcpy(groupList.group[groupList.countGroup].groupName, group);//добавление группы в список
	    groupList.group[groupList.countGroup].cntStud = 0;
	    memset(groupList.group[groupList.countGroup].studID,0,30);
	    groupList.countGroup++;//увеличение кол-ва групп
	  }
	  break;
	  
	case 3://вывод списка групп
      printf("[Администратор / Группы]\n");
	  for (index = 0; index < groupList.countGroup; ++index)
	  {//идем по списку групп
		printf("%d: Имя - ", index);
		printf("%s %d\n",groupList.group[index].groupName,groupList.group[index].cntStud);
		fflush(stdout);
		/*for (int i = 0; i < groupList.group[index].cntStud; ++i)
		{
		  printf("idstud = %d", groupList.group[index].studID[i]);	
		}
		fflush(stdout);*/
	  }
	  break;
	case 4:
	  return;//выход из меню админа
	}
  }	  
}

