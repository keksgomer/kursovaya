#include "db.h"
#include "admin.h"
#include "student.h"
#include <errno.h>

/* Данные хранятся в db.txt. Каждое поле занимает одну строку.
   Пробелы, кавычки и точки с запятой внутри поля сохраняются. */
DataBase::DataBase()
{
  // Только один экземпляр дневника может менять эту базу.
  lock = CreateFileA("db.lock", GENERIC_WRITE, 0, NULL, OPEN_ALWAYS,
                     FILE_FLAG_DELETE_ON_CLOSE, NULL);
}

BOOL DataBase::getConnection()
{
  return lock != INVALID_HANDLE_VALUE;
}

static BOOL ReadText(std::ifstream &file, char *text, int size)
{
  if (!file.getline(text,size)) return FALSE;
  return file.gcount() == (int)strlen(text) + 1 &&
         strspn(text," \t\r") != strlen(text);
}

static BOOL ReadNumber(std::ifstream &file, int limit, int *number)
{
  char line[32], *end;
  if (!ReadText(file,line,sizeof(line))) return FALSE;
  errno = 0;
  long value = strtol(line,&end,10);
  if (errno || *end || value < 0 || value > limit) return FALSE;
  *number = (int)value;
  return TRUE;
}

static BOOL Section(std::ifstream &file, const char *name)
{
  char line[40];
  return ReadText(file,line,sizeof(line)) && !strcmp(line,name);
}

// Сначала читаем размеры для выделения памяти в InitList.
BOOL DataBase::ReadSize(SIZE_LIST *sizes)
{
  if (GetFileAttributesA("db.txt") == INVALID_FILE_ATTRIBUTES)
    return GetLastError() == ERROR_FILE_NOT_FOUND;

  file.open("db.txt");
  if (!file) return FALSE;
  if (file.peek() == EOF) return file.eof() && !file.bad();
  int users, tasks, groups, grades;
  if (!Section(file,"DIARY 1") || !ReadNumber(file,255,&users) || !users ||
      !ReadNumber(file,65535,&tasks) || !ReadNumber(file,255,&groups) ||
      !ReadNumber(file,65535,&grades)) return FALSE;
  sizes->usetListCnt = users;
  sizes->diaryListCnt = tasks;
  sizes->groupListCnt = groups;
  sizes->gradeListCnt = grades;
  return TRUE;
}

BOOL DataBase::ReadDB()
{
  int n;
  if (!Section(file,"[USERS]")) return FALSE;
  for (int i = 0; i < userList.cnt; ++i)
  {
    USER &u = userList.user[i];
    if (!ReadText(file,u.name,sizeof(u.name)) || !ReadText(file,u.login,sizeof(u.login)) ||
        !ReadText(file,u.pass,sizeof(u.pass)) || !ReadNumber(file,ADMIN,&n)) return FALSE;
    u.role = (ROLES)n;
    u.id = (BYTE)i;
    for (int j = 0; j < i; ++j)
      if (!strcmp(u.login,userList.user[j].login)) return FALSE;
  }
  if (!Section(file,"[TASKS]")) return FALSE;
  for (int i = 0; i < diaryList.countRecord; ++i)
  {
    DIARY &d = diaryList.record[i];
    if (!ReadText(file,d.groupName,sizeof(d.groupName)) ||
        !ReadText(file,d.lesson,sizeof(d.lesson)) || !ReadText(file,d.date,sizeof(d.date)) ||
        !ReadText(file,d.task,sizeof(d.task))) return FALSE;
  }
  if (!Section(file,"[GROUPS]")) return FALSE;
  for (int i = 0; i < groupList.countGroup; ++i)
  {
    STUD_GROUP &g = groupList.group[i];
    if (!ReadText(file,g.groupName,sizeof(g.groupName)) || !ReadNumber(file,30,&n))
      return FALSE;
    g.cntStud = (BYTE)n;
    for (int j = 0; j < g.cntStud; ++j)
    {
      if (!ReadNumber(file,userList.cnt-1,&n)) return FALSE;
      g.studID[j] = (BYTE)n;
    }
  }
  if (!Section(file,"[GRADES]")) return FALSE;
  for (int i = 0; i < gradeList.cnt; ++i)
  {
    GRADE &g = gradeList.record[i];
    if (!ReadNumber(file,userList.cnt-1,&n)) return FALSE;
    g.studId = (BYTE)n;
    if (!ReadText(file,g.lesson,sizeof(g.lesson)) || !ReadNumber(file,5,&n) ||
        !ReadText(file,g.date,sizeof(g.date))) return FALSE;
    g.grade = (BYTE)n;
  }
  return Section(file,"[END]") && file.peek() == EOF && !file.bad();
}

BOOL DataBase::WriteDB(const SIZE_LIST *sizes)
{
  if (file.is_open()) file.close();
  std::ofstream out("db.txt.tmp");
  if (!out) return FALSE;
  out << "DIARY 1\n" << sizes->usetListCnt << '\n' << sizes->diaryListCnt << '\n'
      << sizes->groupListCnt << '\n' << sizes->gradeListCnt << '\n';
  out << "[USERS]\n";
  for (int i = 0; i < userList.cnt; ++i)
  {
    USER &u = userList.user[i];
    out << u.name << '\n' << u.login << '\n' << u.pass << '\n' << u.role << '\n';
  }
  out << "[TASKS]\n";
  for (int i = 0; i < diaryList.countRecord; ++i)
  {
    DIARY &d = diaryList.record[i];
    out << d.groupName << '\n' << d.lesson << '\n' << d.date << '\n' << d.task << '\n';
  }
  out << "[GROUPS]\n";
  for (int i = 0; i < groupList.countGroup; ++i)
  {
    STUD_GROUP &g = groupList.group[i];
    out << g.groupName << '\n' << (int)g.cntStud << '\n';
    for (int j = 0; j < g.cntStud; ++j) out << (int)g.studID[j] << '\n';
  }
  out << "[GRADES]\n";
  for (int i = 0; i < gradeList.cnt; ++i)
  {
    GRADE &g = gradeList.record[i];
    out << (int)g.studId << '\n' << g.lesson << '\n' << (int)g.grade << '\n' << g.date << '\n';
  }
  out << "[END]\n";
  out.close();
  if (!out) return FALSE;
  return MoveFileExA("db.txt.tmp","db.txt",MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
}

void DataBase::CloseDB()
{
  if (file.is_open()) file.close();
  CloseHandle(lock);
}
