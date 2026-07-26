#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
// داله للبحث عن كتاب داخل ملف معين
void search_book(int i)
{
    int book_num, found = 0, id;
    char search_name[100], book[100];
    const char *filename;
    FILE *fp1;
    // for user to choose
    printf("\n---Select category---\n");
    printf("1-world literatre books\n2-programming books\n3-novels\n4-religious books\n5-self-development\n");
    printf("choose: ");
    scanf("%d", &book_num);
    switch (book_num)
    {
    case 1:
        filename = "World Literature Books.txt";
        printf("---World Literature Books---\n");
        break;
    case 2:
        filename = "programing book.txt";
        printf("---programing book---\n");
        break;
    case 3:
        filename = "Novels books.txt";
        printf("---Novels books---\n");
        break;
    case 4:
        filename = "Religious Books.txt";
        printf("---Religious Books---\n");
        break;
    case 5:
        filename = "Self-Development Books.txt";
        printf("---Self-Development Books---\n");
        break;
    }
    printf("Enter book name: ");
    scanf("%s", search_name);
    fp1 = fopen(filename, "r");
    if (fp1 == NULL)
    {
        printf("error!");
        return;
    }
    while (fscanf(fp1, "%d %s", &id, book) != EOF)
    {
        if (strstr(book, search_name) != NULL)
        {
            printf("The book is found!:%d %s\n", id, book);
            found = 1;
        }
    }
    if (found == 0)
    {
        printf("the book is not found\n");
    }
    fclose(fp1);
}

// داله لعرض كل الكتب الموجودة في الملف
void disply_book(int i)
{
    int book_num, id;
    FILE *fp1;
    char line1[200];
    const char *filename;
    printf("\n---Select category---\n");
    printf("1-world literatre\n2-programming\n3-novels\n4-religious books\n5-self-development\n");
    printf("choose: ");
    scanf("%d", &book_num);

    switch (book_num)
    {
    case 1:
        filename = "World Literature Books.txt";
        break;
    case 2:
        filename = "programing book.txt";
        break;
    case 3:
        filename = "Novels books.txt";
        break;
    case 4:
        filename = "Religious Books.txt";
        break;
    case 5:
        filename = "Self-Development Books.txt";
        break;
    }
    fp1 = fopen(filename, "r");
    if (fp1 == NULL)
    {
        printf("Error file did't found!");
        return;
    }

    while (fgets(line1, 100, fp1) != NULL)
    {
        printf("%s", line1);
    }
    fclose(fp1);
}
// idداله لاضافة كتاب بالاسم و ال
void add_book(int i)
{
    int book_num, id, id_in, found = 0;
    char add_name[100], add[100];
    const char *filename;
    FILE *fp;
    printf("\n---Select category---\n");
    printf("1-world literatre\n2-programming\n3-novels\n4-religious books\n5-self-development\n");
    printf("choose :");
    scanf("%d", &book_num);
    switch (book_num)
    {
    case 1:
        filename = "World Literature Books.txt";
        break;
    case 2:
        filename = "programing book.txt";
        break;
    case 3:
        filename = "Novels books.txt";
        break;
    case 4:
        filename = "Religious Books.txt";
        break;
    case 5:
        filename = "Self-Development Books.txt";
        break;
    }

    printf("Enter book name you want to add: ");
    scanf("%s", add_name);
    printf("Enter the id: ");
    scanf("%d", &id);
    fp = fopen(filename, "a+");
    if (fp == NULL)
    {
        printf("Error file did'found!");
        return;
    }
    while (fscanf(fp, "%d %s\n", &id_in, add) != EOF)
    {
        if (id == id_in || strcmp(add, add_name) == 0)
        {
            printf("the id or name is found!");
            found = 1;
        }
    }
    if (found == 0)
    {
        fprintf(fp, "\n%d %s", id, add_name);
        printf("Add done!");
    }
    fclose(fp);
}
// idداله لحذف كتاب بال
void delete_book(int i)
{
    int book_num;
    int id, id_del, deleted = 0;
    char deleat_name[100];
    const char *filename;
    FILE *fp, *temp;
    printf("\n---Select category---\n");
    printf("1-world literatre\n2-programming books\n3-novels\n4-religious books\n5-self-development books\n");
    printf("choose :");
    scanf("%d", &book_num);
    switch (book_num)
    {
    case 1:
        filename = "World Literature Books.txt";
        break;
    case 2:
        filename = "programing book.txt";
        break;
    case 3:
        filename = "Novels books.txt";
        break;
    case 4:
        filename = "Religious Books.txt";
        break;
    case 5:
        filename = "Self-Development Books.txt";
        break;
    }
    printf("enter your id: ");
    scanf("%d", &id);
    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error file did'found!");
        return;
    }
    temp = fopen("TXT.txt", "w");
    if (temp == NULL)
    {
        printf("error creating temp file");
        return;
    }
    while (fscanf(fp, "%d %s", &id_del, deleat_name) != EOF)
    {
        if (id != id_del)
        {
            fprintf(temp, "%d %s\n", id_del, deleat_name);
        }
        else
        {
            deleted = 1;
            printf("deleting id:= %d name= %s\n", id, deleat_name);
        }
    }
    fclose(fp);
    fclose(temp);
    if (deleted == 0)
    {
        printf("id not found!");
        remove("TXT.txt");
        return;
    }
    remove(filename);
    rename("TXT.txt", filename);
    printf("deleted done!");
    return;
}
void borrow_book(int i)
{
    int book_num;
    int id, id_borrow, found = 0, already_borrowed = 0;
    char borrow_name[50], name[50];
    FILE *fp, *temp, *borrow_fp;

    printf("\n---Select category---\n");
    printf("1-world literatre books\n2-programming books\n3-novels\n4-religious books\n5-self-development books\n");
    printf("choose :");
    scanf("%d", &book_num);

    // تحديد اسم الملف حسب الاختيار
    const char *filename;
    switch (book_num)
    {
    case 1:
        filename = "World Literature Books.txt";
        break;
    case 2:
        filename = "programing book.txt";
        break;
    case 3:
        filename = "Novels books.txt";
        break;
    case 4:
        filename = "Religious Books.txt";
        break;
    case 5:
        filename = "Self-Development Books.txt";
        break;
    }

    printf("Enter the id: ");
    scanf("%d", &id);
    printf("Enter the book name: ");
    scanf("%s", name);

    // أولاً: التحقق من أن الكتاب غير مستعار بالفعل
    borrow_fp = fopen("BORROW.txt", "r");
    if (borrow_fp != NULL)
    {
        while (fscanf(borrow_fp, "%d %s\n", &id_borrow, borrow_name) != EOF)
        {
            if (id_borrow == id && strcmp(borrow_name, name) == 0)
            {
                printf("This book is already borrowed!\n");
                already_borrowed = 1;
                break;
            }
        }
        fclose(borrow_fp);
    }

    if (already_borrowed)
    {
        return; // الكتاب مستعار، نخرج من الدالة
    }

    // ثانياً: البحث عن الكتاب في الملف الأصلي
    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error file not found!");
        return;
    }
    while (fscanf(fp, "%d %s\n", &id_borrow, borrow_name) != EOF)
    {
        if (id_borrow == id && strcmp(borrow_name, name) == 0)
        {

            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found)
    {
        printf("Book not found!\n");
        return;
    }
    // ثالثاً: إضافة الكتاب إلى ملف الإعارة
    temp = fopen("BORROW.txt", "a");
    if (temp == NULL)
    {
        printf("error opening borrow file");
        return;
    }

    fprintf(temp, "%d %s\n", id, name);
    printf("Borrow done! ID: %d, Name: %s\n", id, name);
    fclose(temp);
}
// داله لعرض جميع الكتب
void show_all_books()
{
    const char *filenames[] = {"World Literature Books.txt", "programing book.txt", "Novels books.txt", "Religious Books.txt", "Self-Development Books.txt", "BORROW.txt"};
    for (int i = 0; i < 6; i++)
    {
        FILE *fp = fopen(filenames[i], "r");
        if (fp != NULL)
        {
            printf("%s\n", filenames[i]);
            fclose(fp);
        }
        else
        {
            printf("error in file");
        }
    }
    return;
}
void exiting()
{
    printf("Exiting...\n");
    exit(0);
}
int main(int argc, char const *argv[])
{
    int menu;
    while (1)
    {
        printf("\n---Mini-Library-Managment-System---\n");
        printf("1-Search for a book\n2-Show books\n3-Borrow a book\n4-Add a book\n5-Delete a book\n6-Show the categories\n7-Exit!\n");
        printf("choose: ");
        scanf("%d", &menu);
        getchar();
        switch (menu)
        {
        case 1:
            search_book(menu);
            break;
        case 2:
            disply_book(menu);
            break;
        case 3:
            borrow_book(menu);
            break;
        case 4:
            add_book(menu);
            break;
        case 5:
            delete_book(menu);
            break;
        case 6:
            show_all_books(menu);
            break;
        case 7:
            exiting(menu);
            break;
        default:
            printf("invalid choice!");
            break;
        }
    }
    return 0;
}