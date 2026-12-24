#include <iostream>
#include <stdio.h>
#include <string>
#include <windows.h>
#include "db.h"
#include "admin.h"
#include "student.h"
#include "teacher.h"

DataBase *db;//указатель на будущий экземпляр
SIZE_LIST sizeLists = {0,0,0,0};

/*
функция получения номера пользователя
*/
int GetUserID(CHAR *pLogin, CHAR *pPass)
{
  BYTE index;
  for (index = 0; index < userList.cnt; ++index)
  {//идем по списку
    if ((strcmp(userList.user[index].login,pLogin) == 0) && (strcmp(userList.user[index].pass,pPass) == 0))
  {//если логин и пароль есть в списке
    return index; //возвращаем номер
  }
  }

  return -1; //ничего не нашлось - возврат -1
}

void Trim(char *s)
{
  size_t first = strspn(s, " \t\r");
  if (first) memmove(s, s + first, strlen(s + first) + 1);
  size_t n = strlen(s);
  while (n && strchr(" \t\r", s[n-1])) s[--n] = 0;
}

// Однобайтовая кодировка Windows-1251, включая Ё.
static unsigned Fold(unsigned char c)
{
  if ((c >= 'A' && c <= 'Z') || (c >= 192 && c <= 223)) return c + 32;
  return c == 168 ? 184 : c;
}

BOOL SameText(const char *a, const char *b)
{
  while (*a && Fold(*a) == Fold(*b)) { ++a; ++b; }
  return !*a && !*b;
}

// Проверка даты без изменения самой строки.
static BOOL ValidDate(const char *s)
{
  if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return FALSE;
  if (strspn(s,"0123456789") != 2 || strspn(s+3,"0123456789") != 2 ||
      strspn(s+6,"0123456789") != 4) return FALSE;

  int day = atoi(s), month = atoi(s+3), year = atoi(s+6);
  int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
  if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) days[2] = 29;
  return year > 0 && month >= 1 && month <= 12 && day >= 1 && day <= days[month];
}

// Результат ввода одного поля.
enum ACTION { ACCEPT, NEXT, PREVIOUS, CANCEL, REPEAT_FIELD };
static ACTION Input(FIELD &field, const char *help)
{
  char *s = field.text;
  int n = (int)strlen(s);
  INPUT_RECORD event;
  DWORD count;
  HANDLE console = GetStdHandle(STD_INPUT_HANDLE);

  printf("%s",field.prompt);
  for (int i = 0; i < n; ++i)
    putchar(field.type == PASSWORD_FIELD ? '*' : (unsigned char)s[i]);
  fflush(stdout);

  while (ReadConsoleInputA(console,&event,1,&count))
  {
    if (event.EventType != KEY_EVENT || !event.Event.KeyEvent.bKeyDown) continue;
    KEY_EVENT_RECORD key = event.Event.KeyEvent;
    unsigned char ch = key.uChar.AsciiChar;

    switch (key.wVirtualKeyCode)
    {
      case VK_F1:
        printf("\nСправка: %s\n",help);
        printf("Enter — принять, Esc — отменить, Backspace — стереть.\n");
        return REPEAT_FIELD;
      case VK_ESCAPE:
        puts("\nОтмена.");
        return CANCEL;
      case VK_TAB:
        putchar('\n');
        if (key.dwControlKeyState & SHIFT_PRESSED) return PREVIOUS;
        return NEXT;
      case VK_RETURN:
        putchar('\n');
        return ACCEPT;
      case VK_BACK:
        if (n > 0) { s[--n] = 0; printf("\b \b"); }
        break;
      default:
        if (ch < 32 || ch == 127) continue;
        if (n >= field.size-1)
        {
          printf("\nДопускается не более %d символов. Исправьте ввод.\n",field.size-1);
          s[0] = 0;
          return REPEAT_FIELD;
        }
        s[n++] = (char)ch;
        s[n] = 0;
        putchar(field.type == PASSWORD_FIELD ? '*' : ch);
    }
    fflush(stdout);
  }
  puts("Откройте программу в консоли Windows.");
  return CANCEL;
}

// Все значения хранятся в тех же массивах, которые передала функция меню.
BOOL ReadFields(FIELD fields[], int count)
{
  int i = 0;
  if (count > 1) puts("Tab — дальше | Shift+Tab — назад | F1 — помощь | Esc — отмена");
  for (int j = 0; j < count; ++j) fields[j].text[0] = 0;
  while (i < count)
  {
    FIELD &f = fields[i];
    ACTION key = Input(f,*f.prompt ? f.prompt : "Введите число по подсказке выше.");
    if (key == CANCEL) return FALSE;
    if (key == REPEAT_FIELD) continue;
    if (key == PREVIOUS)
    {
      if (i > 0) --i;
      continue;
    }
    if (f.type != LOGIN_FIELD && f.type != PASSWORD_FIELD) Trim(f.text);
    if (strspn(f.text," \t") == strlen(f.text))
    {
      puts("Поле не может быть пустым.");
      continue;
    }
    if (f.type == DATE_FIELD && !ValidDate(f.text))
    {
      puts("Такой даты нет. Повторите ввод или нажмите Esc.");
      f.text[0] = 0;
      continue;
    }
    if (f.type == ROLE_FIELD)
    {
      if (!strcmp(f.text,"1")) { if (key == NEXT) { i = 0; continue; } return TRUE; } // преподавателю группа не нужна
      if (strcmp(f.text,"0")) { puts("Введите 0 или 1."); f.text[0] = 0; continue; }
    }
    if (i == count-1 && key == NEXT && count > 1) i = 0;
    else ++i;
  }
  return TRUE;
}

BOOL ReadStdIn(const char *pOutStr, char *pInStr, int pSize)
{
  FIELD field = {pOutStr,pInStr,pSize};
  return ReadFields(&field,1);
}

BOOL ReadLogin(const char *pOutStr, char *pInStr, int pSize)
{
  FIELD field = {pOutStr,pInStr,pSize,LOGIN_FIELD};
  return ReadFields(&field,1);
}

// Как и GetOperation, возвращает TRUE при ошибке ввода.
BOOL ReadMenu(int *pOp, int back, const char *help)
{
  char line[64] = {};
  FIELD field = {"F1 — помощь | Esc — назад | Enter — выбрать\n> ",line,sizeof(line)};
  ACTION key;
  do { key = Input(field,help); } while (key == REPEAT_FIELD || key == PREVIOUS);
  if (key == CANCEL) { *pOp = back; return FALSE; }
  return ParseOperation(line,pOp);
}

/*
функция логирования
*/
int LogIn(void)
{
  int userID;
  char log[255];
  char pass[255];
  int op;
  while (!feof(stdin) && !ferror(stdin))
  {
      printf("\n[Электронный дневник / Вход]\n");
    printf(" 0 - Войти\n 1 - Выйти\n");//вывод меню
    fflush(stdout);
    if (ReadMenu(&op,1,"0 — вход, 1 или Esc — выход.") == TRUE)
    {
    continue;
    }
    switch (op)
    {
      case 0://если операция входа - запрос логина и пароля
      {
        FIELD fields[] = {
          {"Введите логин: ",log,sizeof(log),LOGIN_FIELD},
          {"Введите пароль: ",pass,sizeof(pass),PASSWORD_FIELD}
        };
        if (!ReadFields(fields,2)) break;
        userID = GetUserID(log, pass);//поиск пользователя в списке
        SecureZeroMemory(pass,sizeof pass);
        if (userID == -1) puts("Неверный логин или пароль.");
        if (userID != -1)
        {//номер пользователя был найден - возврат номера
          return userID;
        }
        break;
      }
    case 1:
      return -1;//завершение работы программы
    }
  }
  return -1;
}

/*
инициализация списков
*/
BOOL InitList(void)
{
  if (sizeLists.usetListCnt > 255 || sizeLists.groupListCnt > 255 ||
      sizeLists.gradeListCnt > 65535 || sizeLists.diaryListCnt > 65535) return FALSE;
  if (sizeLists.usetListCnt == 0)
  { //если файл списков пустой, то выделяем под каждый список 10 записей
    userList.user = (USER *)malloc(10 * sizeof(USER));
  userList.size = 10;
    groupList.group = (STUD_GROUP *)malloc(10 * sizeof(STUD_GROUP));
  groupList.size = 10;
  gradeList.record = (GRADE *)malloc(10 * sizeof(GRADE));
  gradeList.size = 10;
  diaryList.record = (DIARY *)malloc(10 * sizeof(DIARY));
  diaryList.size = 10;
    if (!userList.user || !groupList.group || !gradeList.record || !diaryList.record) return FALSE;
  }
  else
  {//если в файле списков есть данные, то под каждый список выделяем размер: кол-во имеющихся записей + 10
  userList.user = (USER *)malloc((sizeLists.usetListCnt + 10) * sizeof(USER));
  userList.cnt = (BYTE)sizeLists.usetListCnt;
  userList.size = 10 + sizeLists.usetListCnt;

    groupList.group = (STUD_GROUP *)malloc((sizeLists.groupListCnt + 10) * sizeof(STUD_GROUP));
    groupList.countGroup = (BYTE)sizeLists.groupListCnt;
  groupList.size = 10 + sizeLists.groupListCnt;

  gradeList.record = (GRADE *)malloc((sizeLists.gradeListCnt + 10) * sizeof(GRADE));
  gradeList.cnt = (WORD)sizeLists.gradeListCnt;
  gradeList.size = 10 + sizeLists.gradeListCnt;

  diaryList.record = (DIARY *)malloc((sizeLists.diaryListCnt + 10) * sizeof(DIARY));
  diaryList.countRecord = (WORD)sizeLists.diaryListCnt;
  diaryList.size = 10 + sizeLists.diaryListCnt;
  }
  return userList.user && groupList.group && gradeList.record && diaryList.record;
}

/*
ф-ия чтения списков из файла
*/
BOOL ReadListFromDB(void)
{
  if (!db->ReadDB()) return FALSE;
  // Проверка данных до обращения к строкам и индексам из файла
  if (userList.user[0].role != ADMIN) return FALSE;
  for (int i = 0; i < userList.cnt; ++i)
  {
    USER &u = userList.user[i];
    if (u.role < STUD || u.role > ADMIN || !memchr(u.name,0,sizeof u.name) ||
        !memchr(u.login,0,sizeof u.login) || !memchr(u.pass,0,sizeof u.pass)) return FALSE;
    u.id = (BYTE)i;
  }
  for (int i = 0; i < groupList.countGroup; ++i)
  {
    STUD_GROUP &g = groupList.group[i];
    if (g.cntStud > 30 || !memchr(g.groupName,0,sizeof g.groupName)) return FALSE;
    for (int j = 0; j < g.cntStud; ++j)
      if (g.studID[j] >= userList.cnt || userList.user[g.studID[j]].role != STUD) return FALSE;
  }
  for (int i = 0; i < gradeList.cnt; ++i)
  {
    GRADE &g = gradeList.record[i];
    if (g.studId >= userList.cnt || userList.user[g.studId].role != STUD ||
        g.grade < 1 || g.grade > 5 || !memchr(g.lesson,0,sizeof g.lesson) ||
        !memchr(g.date,0,sizeof g.date)) return FALSE;
  }
  for (int i = 0; i < diaryList.countRecord; ++i)
  {
    DIARY &d = diaryList.record[i];
    if (!memchr(d.groupName,0,sizeof d.groupName) || !memchr(d.lesson,0,sizeof d.lesson) ||
        !memchr(d.date,0,sizeof d.date) || !memchr(d.task,0,sizeof d.task)) return FALSE;
  }
  return TRUE;
}

/*
функция записи списков в файл
*/
BOOL WriteListToDB(void)
{
  sizeLists.usetListCnt = userList.cnt;
  sizeLists.groupListCnt = groupList.countGroup;
  sizeLists.gradeListCnt = gradeList.cnt;
  sizeLists.diaryListCnt = diaryList.countRecord;
  if (db->WriteDB(&sizeLists)) return TRUE;
  puts("Ошибка сохранения db.txt. Проверьте права и место на диске.");
  return FALSE;
}

int main()
{
  SetConsoleCP(1251);
  SetConsoleOutputCP(1251);
  puts("ЭЛЕКТРОННЫЙ ДНЕВНИК | Галявин Д.А. | 861-ТОП243");
  puts("Оценки, средний балл, задания и отчёты. F1 — помощь, Esc — назад.");
  db = new DataBase();//выделение динамической памяти под экземпляр класса


  int userID;

  USER admin = {0,"admin","admin","admin",ADMIN};//учетная запись админа

  int status = 0;
  if (!db->ReadSize(&sizeLists) || !InitList() || (sizeLists.usetListCnt && !ReadListFromDB()))
  {
    printf("Ошибка загрузки БД. Файл не изменен.\n");
    status = 1;
  }
  else if (!sizeLists.usetListCnt)
  {//первый запуск программы
    memcpy(&userList.user[0], &admin, sizeof(USER));
    userList.cnt = 1;
    if (!WriteListToDB()) status = 1;
  }
  if (!status) puts("БД открыта");
  while (status == 0)
  {
  userID = LogIn(); //получение номера пользователя
  if (userID == -1)
  {//был выбран пункт меню выхода из программы
    if (!WriteListToDB()) status = 1;
    break;
  }
    switch(userList.user[userID].role)
    {//по номеру пользователя определяем роль и выводим соот-щее меню
    case ADMIN:
        AdminMenu();//меню админа

        break;

      case STUD:
        StudMenu((BYTE)userID);//меню студента

       break;

      case TECH:
        TechMenu();//меню учителя

       break;
    }

  }

  db->CloseDB();
  delete db;
  free(userList.user);
  free(groupList.group);
  free(gradeList.record);
  free(diaryList.record);
  return status;
}
