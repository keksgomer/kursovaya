#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <windows.h>
#include "db.h"
#include "admin.h"
#include "student.h"
#include "teacher.h"

//#include <filesystem>

DataBase *db;

int GetUserID(CHAR *pLogin, CHAR *pPass)
{
  BYTE index;
  for (index = 0; index < userList.cnt; ++index)
  {
    if ((strcmp(userList.user[index].login,pLogin) == 0) && (strcmp(userList.user[index].pass,pPass) == 0))
	{
	  return index;	
	}
  }	

  return -1;  
}

int LogIn(void)
{
  int userID;
  char log[255];
  char pass[255];
  int op;
  while(1)
  {
	  printf(" 0 - login\n 1 - exit\n");
	  scanf("%d",&op);
	  switch (op)
	  {
	    case 0:
	      printf("input login and password:\n");
	      scanf("%s %s", log, pass); 
	      userID = GetUserID(log, pass);
	      if (userID != -1)
	      {
	        return userID;	
	      }
		  break;
		case 1:
		  return -1;
	  }  
  }
  return userID;	
}

int main()
{
  
  db = new DataBase();
  
  
  int userID;
 
  USER admin = {0,"admin","admin","admin",ADMIN};
 
  if (db->getConnection())
  {
    std::cout << "db connect\n" << std::endl;
  }
  else
  {
	std::cout << "db not connect\n" << std::endl;  
  }
  
  if (db->ReadDB(&userList,sizeof(USER_LIST)) == 0)
  {
	memcpy((VOID *)&userList.user[0],(VOID *)&admin, sizeof(USER));
	userList.cnt = 1;  
  }
  else
  {
	db->ReadDB(&diaryList,sizeof(DIARY_LIST));
    db->ReadDB(&groupList,sizeof(GROUP_LIST));	
	db->ReadDB(&gradeList,sizeof(GRADE_LIST));	
  }
  
  while(1)
  {
	userID = LogIn();      
	if (userID == -1)
	{
	  db->WriteDB(&userList,sizeof(USER_LIST),0);
	  db->WriteDB(&diaryList,sizeof(DIARY_LIST),1);
	  db->WriteDB(&groupList,sizeof(GROUP_LIST),1);
	  db->WriteDB(&gradeList,sizeof(GRADE_LIST),1);
	  db->CloseDB();
	  free((void *)db);
	  //free((void *)diaryList.record);
	  break;	
	}
    switch(userList.user[userID].role)
    {
	  case ADMIN:
        AdminMenu();

        break;
	
      case STUD:
        StudMenu(userID);

       break;
	
      case TECH:
        TechMenu();

       break;	
    }
  
  }
  
  return 0;
}