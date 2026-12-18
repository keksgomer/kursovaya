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
	VOID CloseDB(VOID){CloseHandle(file);}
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
  CHAR name[20];
  //CHAR lastName[20];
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
	printf("input operation\n  a - add user,\n e - exit\n");  
    scanf("%s", &op);
	switch (op)
	{
    case 'a':
	  printf("input name login pass role(0 - stud, 1 - tech):");
	  if (scanf("%s %s %s %d", user.name,/*user.lastName,*/user.login,user.pass, &user.role) == 4)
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
  char lesson[15];
  BYTE grade;
  char date[15];  
} GRADE;

typedef struct
{
  GRADE record[1000];
  WORD cnt;
}GRADE_LIST;

GRADE_LIST gradeList = {0};

void StudMenu(BYTE pId)
{
  WORD index;	
  printf("STUD MENU\n");	
  for (index = 0; index < gradeList.cnt; ++index)
  {
    if (gradeList.record[index].studId == pId)
	{
	  printf("date:%s, lesson:%s, grade:%d\n", gradeList.record[index].date, gradeList.record[index].lesson, gradeList.record[index].grade);	
	}
  }	  
}
int GetStudID(CHAR *pName)
{
  BYTE index;
  for (index = 0; index < userList.cnt; ++index)
  {
    if ((strcmp(userList.user[index].name,pName) == 0) && (userList.user[index].role == STUD ))
	{
	  return index;	
	}
  }	

  return -1;  
}

void TechMenu(void)
{
  BYTE op;
  char name[15];
  char less[15];
  char date[15];
  BYTE grade;
  WORD index;
  int id;
  while(1)
  {
     printf(" 0 - add grade\n 1 - add home work\n 2 - change grade\n 3 - change home work\n 4 - exit\n");
	 scanf("%d",&op);
	 
	 switch (op)
	 {
		case 0:
          printf("input stud name, lesson, grade, date\n");
		  scanf("%s %s %d %s", name, less, &grade, date);
		  id = GetStudID(name);
		  if (id == -1)
		  {
			printf("no added: wrong name\n");  
		  }
		  else
		  {
			gradeList.record[gradeList.cnt].studId = id;
			strcpy(gradeList.record[gradeList.cnt].lesson, less);
			gradeList.record[gradeList.cnt].grade = grade;
			strcpy(gradeList.record[gradeList.cnt].date, date);
            gradeList.cnt++;
			printf("added\n");
		  }
		  //getch();
          break;
		case 1:
         
          break;
        case 2:
          printf("input number change record:\n");
		  scanf("%d",&index);
		  if (index > gradeList.cnt)
		  {
			printf("wrong number\n");
            break;			
		  }
		  printf("source str:%s %s %d %s\n input new str: ",userList.user[gradeList.record[index].studId].name, gradeList.record[index].lesson, gradeList.record[index].grade, gradeList.record[index].date);
		  scanf("%s %s %d %s", name, less, &grade, date);
		  id = GetStudID(name);
		  if (id == -1)
		  {
			printf("no change: wrong name\n");  
		  }
		  else
		  {
			gradeList.record[index].studId = id;
			strcpy(gradeList.record[index].lesson, less);
			gradeList.record[index].grade = grade;
			strcpy(gradeList.record[index].date, date);
            printf("changed\n");
		  }
          break;
		case 3:
          
		  break;
        case 4:
          return;		
	 }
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
	userID = LogIn();      
	if (userID == -1)
	{
	  db->CloseDB();
	  free((void *)db);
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