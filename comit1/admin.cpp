#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>
#include <windows.h>
#include "admin.h"

GROUP_LIST groupList;
USER_LIST userList;

static BOOL IsUserInList(char *pLogin, BYTE pRole)
{
  for(int index = 0; index < userList.cnt; ++index)
  {
	if ((strcmp(pLogin, userList.user[index].login) == 0) &&  (pRole == userList.user[index].role))
	{
	  return TRUE;	
	}
  }
  return FALSE;  
}

static int GetGroupID(char *pName)
{
  for (int indexGroup = 0; indexGroup < groupList.countGroup; indexGroup++)
  {
    if (strcmp(pName,groupList.group[indexGroup].groupName) == 0)
	{
        return indexGroup;		
	}
  }	
  return -1;  
}

void AdminMenu(void)
{
  CHAR op;
  USER user;
  char group[15];
  int index;
  printf("ADMIN MENU\n");	
  while(1)
  {
	printf("input operation\n  a - add user,\n l - users list\n g - add group\n o - group list\n e - exit\n");  
    scanf("%s", &op);
	switch (op)
	{
    case 'a':
	  printf("input name login pass role(0 - stud, 1 - tech):");
	  if (scanf("%s %s %s %d", user.name,user.login,user.pass, (int *)&user.role) == 4)
	  {
		if ((user.role >= 0) && (user.role < 2))
		{ 
		  if (IsUserInList(user.login,user.role))
		  {
			printf("no added: list have user with input login and role\n");
			break;  
		  }
		  userList.cnt++;
		  memcpy(&userList.user[userList.cnt - 1], &user, sizeof(USER));
		  //db->WriteDB(&userList,sizeof(USER_LIST),0);
		  printf("added\n");
		  if (user.role == 0)
		  {
		    printf("input group: ");
		    scanf("%s",group);
			index = GetGroupID(group);
			if (index == -1)
			{
			  printf("group not found\n");
              break;			  
			}
			groupList.group[index].studID[groupList.group[index].cntStud] = userList.cnt - 1;
			groupList.group[index].cntStud++;
						
			printf("stud added to group %s\n", group);
		  }  
		  
		}
		else
		{
		  printf("no added: wrong role\n");  	
		}
	  }
	  else
	  {
		printf("no added\n");  
	  }
	  break;
	case 'l':
	  printf("Role 0 - stud, 1 - techer, 2 - admin\n");
	  for (index = 0; index < userList.cnt; ++index)
	  {
		printf("%d: name - %s; login - %s; role - %d\n", index, userList.user[index].name, userList.user[index].login, userList.user[index].role);  
	  }
	  break;
	case 'g':
	  
	  printf("input group name: ");
	  scanf("%s",group);
	  strcpy(groupList.group[groupList.countGroup].groupName, group);
	  groupList.countGroup++;
	  break;
	  
	case 'o':
	  for (index = 0; index < groupList.countGroup; ++index)
	  {
		printf("%d: name - %s; \n", index, groupList.group[index].groupName);  
	  }
	  break;
	case 'e':
	  return;
	}
  }	  
}

