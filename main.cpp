#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>
#include <windows.h>

//#include <filesystem>

class DataBase
{
  private:
    BOOL connection = FALSE;
	HANDLE file;
  
  public:
    DataBase() {
		this->file = CreateFile("db.bin",GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (INVALID_HANDLE_VALUE != this->file) 
		{
          this->connection = TRUE;
		}
        
    };
	BOOL getConnection() {return this->connection;}
	DWORD ReadDB(VOID *data, DWORD size){DWORD cnt; ReadFile(this->file,data,size,&cnt,NULL); return cnt;}
	DWORD WriteDB(VOID *data, DWORD size)
	{
		DWORD cnt; 
	    SetFilePointer(this->file,0, NULL,FILE_BEGIN);
		WriteFile(this->file,data,size,&cnt,NULL); 
		return cnt;
	}
};

DataBase *db;

typedef enum
{
  STUD = 0,
  TECH,
  ADMIN  
} ROLES;

typedef struct 
{
  BYTE id;
  CHAR name[255];
  CHAR lastName[255];
  CHAR login[255];
  CHAR pass[255];
  ROLES	role;
}USER;

typedef struct
{
  USER user[255];
  UINT8 cnt;  
}USER_LIST;

USER_LIST userList;



void AdminMenu(void)
{
  CHAR op;
  USER user;
  printf("ADMIN MENU\n");	
  while(1)
  {
	printf("input operation  a - add user, e - exit:\n");  
    scanf("%s", &op);
	switch (op)
	{
    case 'a':
	  printf("input name lastName login pass role(0 - stud, 1 - tech):");
	  if (scanf("%s %s %s %s %d", user.name,user.lastName,user.login,user.pass, &user.role) == 5)
	  {
		if ((user.role >= 0) && (user.role < 2))
		{
		  userList.cnt++;
		  memcpy(&userList.user[userList.cnt - 1], &user, sizeof(USER));
		  db->WriteDB(&userList,sizeof(USER_LIST));
		  printf("added\n");
		}
		else
		{
		  printf("no added\n");  	
		}
	  }
	  else
	  {
		printf("no added\n");  
	  }
	  break;
	case 'e':
	  return;
	}
  }	  
}

typedef struct
{
  BYTE studId;
  char lesson[255];
  char grade;
  char date[50];  
} RECORD;



RECORD recordList[1000] = {0};
void StudMenu(BYTE pId)
{
  WORD index;	
  printf("STUD MENU\n");	
  for (index = 0; index < 1000; ++index)
  {
    if (recordList[index].studId == pId)
	{
	  printf("%s %s %d\n", recordList[index].date, recordList[index].lesson, recordList[index].grade);	
	}
  }	  
}

void TechMenu(void)
{
  while(1)
  {

  }	  
}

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

int main()
{
  
  db = new DataBase();
  
  char log[255];
  char pass[255];
  int userID;
 
  USER admin = {0,"admin","admin","admin","admin",ADMIN};
 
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
  
  /*while(1)
  {
	printf("input login and password:\n");
	scanf("%s %s", log, pass); 
	userID = GetUserID(log, pass);
	if (userID != -1)
	{
	  break;	
	}
  }*/
  
  while(1)
  {
	while(1)
    {
	  printf("input login and password:\n");
	  scanf("%s %s", log, pass); 
	  userID = GetUserID(log, pass);
	  if (userID != -1)
	  {
	    break;	
	  }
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
    

       break;	
    }
  
  }
  
  return 0;
}