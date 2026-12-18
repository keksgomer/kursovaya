#include <iostream>
#include <stdio.h>
#include <string>
//#include <conio.h>
//#include <fstream>
#include <windows.h>
#include "db.h"

/*
Класс работы с файлом данных, хранящим структуры

*/

/*Определение конструктора*/
DataBase::DataBase() 
{
		connection = FALSE;//инициализация переменной открытия файла
		this->file = CreateFile("db.bin",GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);//открытие файла
        if (INVALID_HANDLE_VALUE != this->file) 
		{//файл открылся успешно - установка переменной в TRUE
          this->connection = TRUE;
		}
        
};
	
/*метод чтения состояния открытия файла*/
BOOL DataBase::getConnection(VOID) 
{
	return this->connection;
}

/*метод чтение данных из файла*/
DWORD DataBase::ReadDB(VOID *pData, DWORD pSize)
{
	DWORD cnt; 
	ReadFile(this->file,pData,pSize,&cnt,NULL); //чтение данных во входной параметр pData размером pSize
	return cnt;//возврат кол-ва считанных данных
}
	
/*метод записи данных в файла*/	
DWORD DataBase::WriteDB(VOID *pData, DWORD pSize, BYTE pPosition)
{
		DWORD cnt; 
		if (pPosition == 0)
		{//если неоходимо записывать данные сначала файла
	      SetFilePointer(this->file,0, NULL,FILE_BEGIN);//установка курсора на начало файла
		}
		WriteFile(this->file,pData,pSize,&cnt,NULL); //запись данных pData в файл
		return cnt;
}

/*метод закрытия файла*/
VOID DataBase::CloseDB(VOID)
{
	CloseHandle(this->file);//закрыть файл
}



