#include <iostream>
#include <stdio.h>
#include <string>
#include <conio.h>
#include <fstream>
#include <windows.h>

typedef struct
{
  DWORD usetListCnt;
  DWORD diaryListCnt;
  DWORD groupListCnt;
  DWORD gradeListCnt; 
} SIZE_LIST;


class DataBase
{
  private:
    BOOL connection;
	HANDLE file;
  
  public:
    DataBase() ;
	BOOL getConnection();
	DWORD ReadDB(VOID *data, DWORD size);
	DWORD WriteDB(VOID *data, DWORD size, BYTE position);
	VOID CloseDB(VOID);
};



