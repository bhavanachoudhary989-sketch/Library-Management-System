#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[50];
    char author[50];
    int issued;   // 0 = available, 1 = issued
};

void addBook();
void displayBooks();
void searchBook();
void issueBook();
void returnBook();
void deleteBook();

int main() {
    int choice;

    do {
        printf("\n===== Library Management System =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. Delete Book\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: deleteBook(); break;
            case 7: printf("Exiting program...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);

    return 0;
}
void addBook() {
    FILE *fp = fopen("library.dat", "ab");
    struct Book b;

    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    getchar();

    printf("Enter Book Title: ");
    fgets(b.title, 50, stdin);
    b.title[strcspn(b.title, "\n")] = 0;

    printf("Enter Author Name: ");
    fgets(b.author, 50, stdin);
    b.author[strcspn(b.author, "\n")] = 0;

    b.issued = 0;

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("Book added successfully!\n");
}
void displayBooks() {
    FILE *fp = fopen("library.dat", "rb");
    struct Book b;

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("\n%-5s %-30s %-25s %-10s\n",
           "ID", "Title", "Author", "Status");
    printf("---------------------------------------------------------------\n");
    while (fread(&b, sizeof(b), 1, fp)) {
        printf("%-5d %-30s %-25s %-10s\n",
               b.id,
               b.title,
               b.author,
               b.issued ? "Issued" : "Available");
    }

    fclose(fp);
}


void searchBook() {
    FILE *fp = fopen("library.dat", "rb");
    struct Book b;
    int id, found = 0;

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            printf("\nBook Found!");
            printf("\nTitle: %s", b.title);
            printf("\nAuthor: %s", b.author);
            printf("\nStatus: %s\n", b.issued ? "Issued" : "Available");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found!\n");

    fclose(fp);
}
void issueBook() {
    FILE *fp = fopen("library.dat", "rb+");
    struct Book b;
    int id;

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id && b.issued == 0) {
            b.issued = 1;
            fseek(fp, -(long)sizeof(b), SEEK_CUR);
            fwrite(&b, sizeof(b), 1, fp);
            printf("Book issued successfully!\n");
            fclose(fp);
            return;
        }
    }

    printf("Book not available or not found!\n");
    fclose(fp);
}
void returnBook() {
    FILE *fp = fopen("library.dat", "rb+");
    struct Book b;
    int id;

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id && b.issued == 1) {
            b.issued = 0;
            fseek(fp, -(long)sizeof(b), SEEK_CUR);
            fwrite(&b, sizeof(b), 1, fp);
            printf("Book returned successfully!\n");
            fclose(fp);
            return;
        }
    }

    printf("Invalid return request!\n");
    fclose(fp);
}
void deleteBook() {
    FILE *fp = fopen("library.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct Book b;
    int id, found = 0;

    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id != id)
            fwrite(&b, sizeof(b), 1, temp);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove("library.dat");
    rename("temp.dat", "library.dat");

    if (found)
        printf("Book deleted successfully!\n");
    else
        printf("Book not found!\n");
}

