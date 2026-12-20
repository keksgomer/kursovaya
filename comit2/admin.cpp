#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>
#include <windows.h>
#include "admin.h"

GROUP_LIST groupList;//список групп
USER_LIST userList;//список пользователей


/*
функция определения по логину и роли наличия пользователя в списке пользователей
*/
static BOOL IsUserInList(char *pLogin, BYTE pRole)
{
  for(int index = 0; index < userList.cnt; ++index)
  {//идем по списку юзеров
	if ((strcmp(pLogin, userList.user[index].login) == 0) &&  (pRole == userList.user[index].role))
	{//есть совпадение логина и роли 
	  return TRUE;	//возврат истины
	}
  }
  return FALSE;//ничего не нашлось - возврат лжи  
}

/*
функция получения номера группы по названию группы
*/
static int GetGroupID(char *pGroupName)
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
меню администратора
*/
void AdminMenu(void)
{
  CHAR op;
  USER user;
  char group[15];
  int index;
  wprintf(L"Меню администратора\n");	
  while(1)
  {
	wprintf(L" Введите операцию на латинском языке:\n a - добавить пользователя,\n l - вывести список пользователей\n g - добавить группу\n o - вывести список групп\n e - выйти\n");  
    scanf("%s", &op);
	switch (op)
	{
    case 'a'://операция добавления пользователя
	  wprintf(L"введите логин пароль и номер роли пользователя через пробел (роль 0 - студент, роль 1 - учитель):");
	  if (scanf("%s %s %s %d", user.name,user.login,user.pass, (int *)&user.role) == 4)//чтение данных
	  {//все данные были считаны
		if ((user.role >= 0) && (user.role < 2))
		{ //номер роли в допустимом диапазоне
		  if (IsUserInList(user.login,user.role))//проверка добавляемого пользователя по логину и роли
		  {//пользователь уже есть в списке
			wprintf(L"пользователь не был добавлен: пользователь с указанным логином и ролью уже существует\n");
			break;  
		  }
		  userList.cnt++;//увеличение кол-ва пользователей
		  memcpy(&userList.user[userList.cnt - 1], &user, sizeof(USER));//добавление добавленного пользователя в список
		  //db->WriteDB(&userList,sizeof(USER_LIST),0);
		  wprintf(L"пользователь добавлен\n");
		  if (user.role == 0)
		  {//если добавленный пользователь студент, то надо добавить его в группу
		    wprintf(L"введите имя группы: ");
		    scanf("%s",group);//чтение имени группы
			index = GetGroupID(group);//получение номера группы по имени
			if (index == -1)
			{
			  wprintf(L"группа не найдена\n");
              break;			  
			}
			groupList.group[index].studID[groupList.group[index].cntStud] = userList.cnt - 1;//включение номера пользователя в группу
			groupList.group[index].cntStud++;//увеличение кол-ва студентов в группе
						
			wprintf(L"студент был добавлен в группу %s\n", group);
		  }  
		  
		}
		else
		{
		  wprintf(L"пользователь не был добавлен: неверный номер роли, допустимы 0 и 1\n");  	
		}
	  }
	  else
	  {
		wprintf(L"Пользователь не добавлен, не все данные были введены\n");  
	  }
	  break;
	case 'l'://вывод списка пользователей
	  wprintf(L"Роль 0 - студент, 1 - учитель, 2 - администратор\n");
	  for (index = 0; index < userList.cnt; ++index)
	  {//идем по списку пользователей
		wprintf(L"%d: Имя - %s; логин - %s; роль - %d\n", index, userList.user[index].name, userList.user[index].login, userList.user[index].role);//выводим данные  
	  }
	  break;
	case 'g':
	  //добавление группы 
	  wprintf(L"введите название группы: ");
	  scanf("%s",group);//чтение названия
	  strcpy(groupList.group[groupList.countGroup].groupName, group);//добавление группы в список
	  groupList.countGroup++;//увеличение кол-ва групп
	  break;
	  
	case 'o'://вывод списка групп
	  for (index = 0; index < groupList.countGroup; ++index)
	  {//идем по списку групп
		wprintf(L"%d: name - %s; \n", index, groupList.group[index].groupName); //выводим данные 
	  }
	  break;
	case 'e':
	  return;//выход из меню админа
	}
  }	  
}

