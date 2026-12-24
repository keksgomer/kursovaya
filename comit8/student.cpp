#include <stdio.h>
#include <fstream>
#include <iomanip>
#include "admin.h"
#include "student.h"


GRADE_LIST gradeList;//объявления списка оценок
DIARY_LIST diaryList; //объявление списка ДЗ

/*
функция получения названия группы по номеру студента
*/
void GetGroupName(BYTE pStudId, char *pGroupName)
{
  pGroupName[0] = '\0';
  for (int indexGroup = 0; indexGroup < groupList.countGroup; indexGroup++)
  {//идем по списку групп
    for (int indexID = 0; indexID < groupList.group[indexGroup].cntStud; ++indexID)
  { //идем по списку номеров студентов в группе
    if (groupList.group[indexGroup].studID[indexID] == pStudId)
    { //номер студента в группе совпал с номером из параметра
      strcpy(pGroupName,groupList.group[indexGroup].groupName);
        return; //завершение поиска
    }
  }
  }
}

// Отчёт содержит только оценки вошедшего студента.
static void ExportGrades(BYTE id)
{
  char filename[40], group[15] = {};
  int count = 0, sum = 0;
  snprintf(filename,sizeof(filename),"grades_%u.txt",(unsigned)id);
  if (GetFileAttributesA(filename) != INVALID_FILE_ATTRIBUTES)
  {
    int answer;
    printf("Заменить отчёт %s? (1 - да, 0 - нет): ",filename);
    if (GetOperation(&answer) || answer != 1) return;
  }
  std::ofstream out(filename);
  if (!out) { printf("Не удалось создать отчёт.\n"); return; }
  GetGroupName(id,group);
  out << "ЭЛЕКТРОННЫЙ ДНЕВНИК. УСПЕВАЕМОСТЬ\n\n"
      << "Студент: " << userList.user[id].name << "\nГруппа: " << group
      << "\n\nДата            Предмет         Оценка\n"
      << "--------------------------------------\n";
  for (int i = 0; i < gradeList.cnt; ++i)
  {
    GRADE &g = gradeList.record[i];
    if (g.studId != id) continue;
    out << std::left << std::setw(16) << g.date << std::setw(16) << g.lesson
        << (int)g.grade << '\n';
    ++count;
    sum += g.grade;
  }
  out << "\nКоличество оценок: " << count << '\n';
  if (count) out << "Средний балл: " << std::fixed << std::setprecision(2)
                 << (double)sum / count << '\n';
  else out << "Оценок пока нет.\n";
  out.close();
  if (!out)
    printf("Ошибка сохранения отчёта.\n");
  else printf("Отчёт сохранён в %s\n",filename);
}

/*
функция работы с меню студента
*/
void StudMenu(BYTE pStudId)
{
  WORD index;
  int op;
  DWORD sum = 0;
  DWORD count = 0;
  char groupName[15] = {0};
  while (!feof(stdin) && !ferror(stdin))
  {
    printf("\n[Главное меню / Студент]\n");
    printf(" 0 - вывести оценки\n 1 - вывести список домашних заданий\n 3 - сохранить отчёт об оценках\n 2 - выйти\n");//вывод меню
  fflush(stdout);
  if (ReadMenu(&op,2,"0 — оценки и среднее, 1 — задания, 3 — отчёт в папке программы.") == TRUE)
  {
    continue;
  }


   switch (op)
   {
    case 0:  //выполнение операции вывода оценок студента
          printf("[Студент / Оценки]\n");
          sum = count = 0;
          for (index = 0; index < gradeList.cnt; ++index)
          {//идем по всему списку оценок
            if (gradeList.record[index].studId == pStudId)
          {//номер студента в списке совпал с номером студента из параметра
            //wprintf(L"Дата:%s, предмет:%s, оценка:%d\n", gradeList.record[index].date, gradeList.record[index].lesson, gradeList.record[index].grade);//вывод данных
        printf("Дата:");
        printf("%s, ",gradeList.record[index].date) ;
        printf("предмет:");
        printf("%s, ",gradeList.record[index].lesson) ;
        printf("оценка:");
        printf("%d\n",gradeList.record[index].grade);
        fflush(stdout);
              count++;//подсчет кол-ва оценок
        sum += gradeList.record[index].grade;//подсчет суммы оценок
          }
      }
          if (count == 0) printf("Оценок пока нет.\n");
          else printf("Средний балл = %.2f\n", (double)sum / count);
      fflush(stdout);
      break;

    case 1://выполнение операции вывода домашних заданий
          printf("[Студент / Домашние задания]\n");
      GetGroupName(pStudId,groupName);//определяем в какой группе числится интересующий нас студент
          if (groupName[0] == '\0')
      {//ничего не нашлось
      printf("невозможно вывести домашние задания: студент не принадлежит никакой группе\n");
            fflush(stdout);
      }
      else
      {//группа студента нашлась
          //printf("group = %s %d\n",groupName, pStudId);
      BOOL hasTask = FALSE;
      for (index = 0; index < diaryList.countRecord; ++index)
      {//идем по списку домашних заданий
        if (SameText(groupName,diaryList.record[index].groupName))
        {//нашлось дз для группы
          //wprintf(L"Предмет - %s, домашнее задание - %s, дата - %s\n", diaryList.record[index].lesson, diaryList.record[index].task, diaryList.record[index].date);//вывод данных
        hasTask = TRUE;
        printf("Предмет - ");
        printf("%s, ", diaryList.record[index].lesson);
        printf("домашнее задание - ");
        printf("%s, ", diaryList.record[index].task);
        printf("дата - ");
        printf("%s\n", diaryList.record[index].date);
        fflush(stdout);
              }
      }
      if (!hasTask) puts("Домашних заданий нет.");
      }
      break;

        case 3:
          printf("[Студент / Отчёт об оценках]\n");
          ExportGrades(pStudId);
          break;
    case 2://выполнение операции выхода из меню студента
      return;
   }
  }
}
