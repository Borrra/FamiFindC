#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>

#include "DataTank.h" // мой заголовочный файл

/* здесь начинается блок Декларации Функций, т.е. перечисляютя только названия функций, вызвращаемый ими
   результат и список Аргументов. Сами Функции (их тела) находятся вконце файла (после main) */

int fieldSortAndCount (char* v, struct GameDescr* k);
int nameSortAndCount  (char* v, struct GameDescr* k);
struct GameDescr* superFunc (char* v, struct GameDescr* k);
struct GameDescr* convertArray (struct GameDescr* k);
void structArrFree (struct GameDescr* k, int z);

/* создадим Глобальную переменную для подсчета размера массива Структур,
   для выделения Динамической Памяти */

int arrNum=0;

int wordLength; // под длину вводимого слова

int main() {

    system("chcp 1251>nul");   // Команда отображения кирилицы

    /* создадим Указатель на Структуру (p), а затем сделаем так, чтобы он указывал на наш Массив Структур
       games (расположен в SortStuff.h) - т.е. сначала он ссылается на полный массив. А далее
       этот указатель сможет ссылаться на массивы структур, других размеров */

    char* userInput[30]; // переменная (Массив знаков) под вводимое пользователем слово

    arrNum = sizeof(games) / sizeof(games[1]);     // вычисляем размер Массива Структур games

    /* выделяем Дин Память под наш Массив Структур Games и заполняем его */

    struct GameDescr* p = convertArray (games);

    /* создадим главный цикл - для выхода нужно будет ввести "end" */

    while (strcmp(userInput,"end")) {

        /* очищаем консоль */

        system ("cls"); // функция вроде очищает Консоль
        printf("\n");

        /* заглавное "Меню" программы */

        printf("\n\n\tВведите Название Игры (или его часть), Имя Издателя, Маппер или Год.\n");

        /* считываем вводимое пользователем слово в переменную userInput */

        scanf(" %[^\n]", &userInput);

        /* определяем длину введенного слова используя функцию "strlen" */

        wordLength = strlen (userInput);

        /* если введеное слово не равно ни "end" ни "all" ждем нажатия любой клавиши */

        if ( (strcmp(userInput, "end")) && (strcmp(userInput, "all")) ) {

            ///////////// "укажем" на отсортирванный динамиечский массив - это самый экшн этой проги /////////////

            p = superFunc (userInput, p);

            getch();
        }

        /* если вводим "all" или когда в массиве одна игра или вообще ничего не нашлось -
           очишаем память, делаем ссылку на целый массив структур и arrNum приводим к
           начальному числу */

        if ( (!strcmp((userInput), "all")) || arrNum==1 || arrNum==0 ) {

            /* освобождаем Память */

            structArrFree (p, arrNum);

            /* восстанавливаем размер целого Массива Структур */

            arrNum     = sizeof(games)   / sizeof(games[1]);

            /* выделяем Дин Память под наш Массив Структур Games и заполняем его заново */

            p = convertArray (games);

            printf("\n\tМассив обновился\n");

            getch();
        }

    } // конец while

    //system("pause>nul");  // Задержка закрытия консольного окна

    /* при выходе из проги, очищаем Память */

    structArrFree (p, arrNum);

    printf("\n\tКонец Проги\n"); // чтобы было понятно

    return 0;

} // конец main

//////////////////* Блок Функций *////////////////////

/* В каждом цикле for в конце видим k++; - это механизм "Арифметики Указателей"
т.е. увеличиваем указатель на массив на 1 и переходим к следующему его члену */

/* 1.1 Функция пробегается по массиву Структур и считает совпадения по полям */

int fieldSortAndCount (char* v, struct GameDescr* k) {

    int m=0;

    for (int i=0; i<arrNum; i++) {

        if ( !strcmp((k->criator), v) || !strcmp((k->mapper), v) || !strcmp((k->year), v) ) {

            m++;
        }

        k++; // увеличиваем указатель на 1
    }

    return m;
}

/* 1.2 Функция пробегается по массиву Структур и считает совпадения в названиях Игр */

int nameSortAndCount (char* v, struct GameDescr* k) {

    int m=0;

    for (int i=0; i<arrNum; i++) {

        if (strstr(k->name, v)) {

            m++;
        }

        k++; // увеличиваем указатель на 1
    }

    return m;
}

/* 2. Функция сортирует, выводит на экран и записывает отсортированное в дин массив Структур.
    Это основная функция проекта. В ней используются все остальные 3 функции (т.е. все кроме
    convertArray) */

struct GameDescr* superFunc (char* v, struct GameDescr* k) {

    /* создадим указатель на структуру, чтобы записать туда указатель k, который мы изначально
       передаем в функцию. Т.к. мы будем использовать арфметику указателей (k++) его значение
       будет меняться, а при освобождении памяти, нам нужно использовать оригинальное (изначальное)
       значение указателя. Вот мы и будем освобождать Память по указателю 'fristPoin' */

    struct GameDescr* firstPoint = k;

    int m = 0; // счетчик совпадений

    /* создадим указатель на структуру, которую будем возвращать в виде Дин Массива Структур */

    struct GameDescr* e;

    /* сортируем и считаем элементы используя предыдущую функцию (№1.1)
       если совпадения есть, newArrNum будет кол-вом элементов следующего (возвращаемого) массива */

    int newArrNum = fieldSortAndCount (v, k);

    /* условие, если совпадение по Полям есть */

    if (newArrNum>0) {

        /* заводим Дин массив размером с отсортированный */

        e = malloc(newArrNum*sizeof(struct GameDescr));

        /* выводим на экран совпавшие элементы, заполняем Дин Массив найденными элементами */

        for (int i=0; i<arrNum; i++) {

            if ( !strcmp((k->criator), v) || !strcmp((k->mapper), v) || !strcmp((k->year), v) ) {

                printf("\n%3d.         Name:      %s\n             Criator:   %s\n             Mapper:    %s\n             Year:      %s\n             Comment:   %s\n\n",
                    m+1, k->name, k->criator, k->mapper, k->year, k->cartrige);

                /* за каждую итерацию записываем одну отсортированную Структуру в Дин Массив (по полям) */

                e[m].name     =k->name;
                e[m].criator  =k->criator;
                e[m].mapper   =k->mapper;
                e[m].year     =k->year;
                e[m].cartrige =k->cartrige;

                m++; // считаем совпадения
            }

            k++; // увеличиваем указатель на 1
        }
    }

    /* условие, если в предидущем блоке не нашлось совпадений по Полям */

    else if (newArrNum==0) {

        /* считаем кол-во совпадений в Именах Игр */

        newArrNum = nameSortAndCount (v, k);

        /* заводим Дин массив размером с отсортированный */

        e = malloc(newArrNum*sizeof(struct GameDescr));

        for (int i=0; i<arrNum; i++) {

            if (strstr(k->name, v)) {

                printf("\n%3d.         Name:      %s\n             Criator:   %s\n             Mapper:    %s\n             Year:      %s\n             Comment:   %s\n\n",
                    m+1, k->name, k->criator, k->mapper, k->year, k->cartrige);

                /* за каждую итерацию записываем одну отсортированную Структуру в Дин Массив (по полям) */

                e[m].name     =k->name;
                e[m].criator  =k->criator;
                e[m].mapper   =k->mapper;
                e[m].year     =k->year;
                e[m].cartrige =k->cartrige;

                m++;
            }

            k++; // увеличиваем указатель на 1
        }
    }

    /* освобождаем Дин Массив который передавали в функцию, с указанием кол-ва элементов (первоначальным) */

    structArrFree (firstPoint, arrNum);

    arrNum = newArrNum; // обновляем arrNum до кол-ва найденых элементов

    /* это условие когда введеное слово не равно ни end ни all, т.е. именно && */

    if ( (strcmp(v, "end")) && (strcmp(v, "all")) ) {

        printf("\n\t%d игр(ы) %s\n\n", m, v);
    }

    /* возвращаем вновь созданный массив (уже размером newArrNum) */

    return e;
}

/* 3. Функция по освобождению Памяти передаваемого в нее Дин Массива Структур */

void structArrFree (struct GameDescr* k, int z) {

    if(k) {

        free(k);
        printf("\tОсвободили память. Было %d элементов.\n", z);

    } else {

        printf("\n\tДинамический Массив Не был создан\n");
    }
}

/*4. Функция которая будет переводить наш Массив Структур (статический)
     в Дин Массв Структур */

struct GameDescr* convertArray (struct GameDescr* k) {

    /* выделяем память под Дин Массив */

    struct GameDescr* p = malloc(arrNum*sizeof(struct GameDescr));

    /* заполняем наш Дим Массив Массивом Стуктур games */

    for (int i=0; i<arrNum; i++) {

        /* за каждую итерацию записываем одну Структуру в Дин Массив (по полям) */

        p[i].name     =k[i].name;
        p[i].criator  =k[i].criator;
        p[i].mapper   =k[i].mapper;
        p[i].year     =k[i].year;
        p[i].cartrige =k[i].cartrige;
    }

    return p;
}
