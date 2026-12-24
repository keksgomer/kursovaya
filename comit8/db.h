#pragma once
#include <iostream>
#include <stdio.h>
#include <string>
#include <fstream>
#include <windows.h>

struct SIZE_LIST
{
  DWORD usetListCnt;
  DWORD diaryListCnt;
  DWORD groupListCnt;
  DWORD gradeListCnt;
};


class DataBase
{
  private:
    std::ifstream file;
  public:
    DataBase() = default;
    BOOL ReadSize(SIZE_LIST *sizes);
    BOOL ReadDB();
    BOOL WriteDB(const SIZE_LIST *sizes);
    void CloseDB();
};

