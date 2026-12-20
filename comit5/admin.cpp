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
функция чтения операции меню
*/
BOOL GetOperation(int *pOp)
{
  BOOL result = FALSE;	
  if (scanf("%d", pOp) != 1)//чтение операции
  {//если введено несколько параметров - ошибка
    printf("введено неверное количество параметров операции\n");
	result = TRUE;
  }	
  fflush(stdout);
  fflush(stdin);
  
  return result;  
}

/*
меню администратора
*/
void AdminMenu(void)
{
  int op;
  USER user;
  char group[15];
  int index;
  BOOL groupIs;
  printf("Меню администратора\n");	
  while(1)
  {
	printf(" Введите операцию:\n 0 - добавить пользователя,\n 1 - вывести список пользователей\n 2 - добавить группу\n 3 - вывести список групп\n 4 - выйти\n");  
	fflush(stdout);
    /*scanf("%d", &op);
	fflush(stdin);*/
	if (GetOperation(&op) == TRUE)
	{
	  continue;	
	}
	switch (op)
	{
    case 0://операция добавления пользователя
	  //wprintf(L"введите логин пароль и номер роли пользователя через пробел (роль 0 - студент, роль 1 - учитель):");
	  ReadStdIn((char *)"Введите имя пользоваетля: ", user.name, 255);
	  ReadStdIn((char *)"Введите логин пользоваетля: ", user.login, 255);
	  ReadStdIn((char *)"Введите пароль пользователя: ", user.pass, 255);
	  printf((char *)"Введите роль пользователя (роль 0 - студент, роль 1 - учитель):");
	  fflush(stdout);
	  
	  if (scanf("%d", (int *)&user.role) != 1)
	  {
		printf("Введено неверное количество параметров для роли\n"); 
        fflush(stdin);		
	  }
	  fflush(stdin);
	  
	 // if (scanf("%s %s %s %d", user.name,user.login,user.pass, (int *)&user.role) == 4)//чтение данных
	 // {//все данные были считаны
		if ((user.role >= 0) && (user.role < 2))
		{ //номер роли в допустимом диапазоне
		  if (IsUserInList(user.login,user.role))//проверка добавляемого пользователя по логину и роли
		  {//пользователь уже есть в списке
			printf("пользователь не был добавлен: пользователь с указанным логином и ролью уже существует\n");
			fflush(stdout);
			break;  
		  }
		  userList.cnt++;//увеличение кол-ва пользователей
		  memcpy(&userList.user[userList.cnt - 1], &user, sizeof(USER));//добавление добавленного пользователя в список
		  if (userList.cnt == userList.size)
		  {//кол-во записей достигло размера списка
			userList.size += 10;//увеличиваем размер на 10  
			userList.user = (USER *)realloc(userList.user, userList.size);//переопределяем память  
		  }
		  //db->WriteDB(&userList,sizeof(USER_LIST),0);
		  printf("пользователь добавлен\n");
		  fflush(stdout);
		  if (user.role == 0)
		  {//если добавленный пользователь студент, то надо добавить его в группу
		    /*wprintf(L"введите имя группы: ");
		    scanf("%s",group);*///чтение имени группы
			ReadStdIn((char *)"введите имя группы: ", group, 15);
			index = GetGroupID(group);//получение номера группы по имени
			if (index == -1)
			{
			  printf("группа не найдена\n");
			  fflush(stdout);
              break;			  
			}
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
	 /*}
	  else
	  {
		wprintf(L"Пользователь не добавлен, не все данные были введены\n");  
	  }*/
	  break;
	case 1://вывод списка пользователей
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
	  //добавление группы 
	  ReadStdIn((char *)"введите название группы: ", group, 15);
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
	    strcpy(groupList.group[groupList.countGroup].groupName, group);//добавление группы в список
	    groupList.group[groupList.countGroup].cntStud = 0;
	    memset(groupList.group[groupList.countGroup].studID,0,30);
	    groupList.countGroup++;//увеличение кол-ва групп
	    if (groupList.countGroup == groupList.size)
	    {//кол-во групп достигло размера списка
		  groupList.size += 10;//увеличиваем размер списка на 10
          groupList.group = (STUD_GROUP *)realloc(groupList.group,groupList.size);//переопределяем размер списка на 10 записей больше		
	    }
	  }
	  break;
	  
	case 3://вывод списка групп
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

