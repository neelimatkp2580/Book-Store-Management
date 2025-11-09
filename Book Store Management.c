/*
 * ================================================================
 * Book Store Management System 
 * ================================================================
 * This program is a simple console-based application to manage a book store's inventory.
 * It demonstrates core C concepts from our syllabus:
 * - UNIT-I: Variables (int, float, char), I/O (printf, scanf, fgets)
 * - UNIT-II: Control Statements (while, switch-case, do-while, if-else)
 * - UNIT-III: Arrays & Strings (char arrays for names, strcmp)
 * - UNIT-IV: Functions (Modular code with functions for each feature)
 * - UNIT-V: Pointers (FILE pointers, passing pointers to functions)
 * - UNIT-VI: Structures (to define 'Book') & File Handling (to store data)
 *
 */

#include <stdio.h>    // For Standard I/O functions (printf, scanf)
#include <string.h>   // For string functions (strcmp)
#include <stdlib.h>   // For exit() function

// Define the name of the file to store data
#define FILENAME "bookstore.txt"
// * Using a Structure to represent a Book.
struct Book {
    int id;                 // Book ID
    char bookName[100];      // String (char array)
    char authorName[100];    // String (char array)
    char publisherName[100]; // String (char array)
    float cost;             // Float data type 
    int quantity;           // Integer data type 
    int sold;               // Integer data type 
    float rating;           // Float data type 
    char opinion[200];     // String (char array) 
};
// Function Prototypes
void clearInputBuffer();        // Helper function to clear leftover input
void addBook();                 // Corresponds to Adding the record
void displayAllBooks();         // Corresponds to Displaying the record
void searchBook();              // Corresponds to Searching
void updateBook();              // Corresponds to Updating the record
void deleteBook();              // Corresponds to Delete a record
int doesIdExist(int id);      // Helper to check for duplicate ID's

// Main Function - Program execution starts here
int main() {
    int choice; // Variable

    do {
        // Display the main menu
        printf("\n===================================\n");
        printf("  Book Store Management System\n");
        printf("===================================\n");
        printf("1. Add New Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Update Book Record\n");
        printf("5. Delete Book Record\n");
        printf("6. Save and Exit\n");
        printf("-----------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            choice = -1;
            continue;
        }
        
        clearInputBuffer(); // Clear newline left by scanf

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayAllBooks();
                break;
            case 3:
                searchBook();
                break;
            case 4:
                updateBook();
                break;
            case 5:
                deleteBook();
                break;
            case 6:
                printf("\nThank you for using the system.save data Goodbye!\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    return 0; // Exit program
}

// Helper function to clear the input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Helper function to check if an ID already exists in the file
// Returns 1 (true) if ID is found, 0 (false) otherwise.
int doesIdExist(int id) {
    FILE *fp;
    struct Book tempBook;

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        return 0; // File doesn't exist, so ID cannot exist
    }

    // Read file line by line
    while (fscanf(fp, "%d %[^\n] %[^\n] %[^\n] %f %d %d %f %[^\n]\n",
                  &tempBook.id,
                  tempBook.bookName,
                  tempBook.authorName,
                  tempBook.publisherName,
                  &tempBook.cost,
                  &tempBook.quantity,
                  &tempBook.sold,
                  &tempBook.rating,
                  tempBook.opinion) != EOF)
    {
        // Check if the ID from the file matches the ID we are looking for
        if (tempBook.id == id) {
            fclose(fp);
            return 1; // ID found
        }
    }
  fclose(fp);
    return 0; // ID not found
}

// Function to add a new book record
void addBook() {
    FILE *fp;
    struct Book newBook;
    int isUnique = 0;

    printf("\n--- Add New Book ---\n");

    // Get unique ID from user ---
    do {
        printf("Enter Book ID (must be unique): ");
        if (scanf("%d", &newBook.id) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue; // Ask for ID again
        }
        clearInputBuffer(); // Clear the newline

        // Check if the ID already exists
        if (doesIdExist(newBook.id)) {
            printf("Error: ID %d already exists. Please enter a different ID.\n", newBook.id);
            isUnique = 0; // Not unique, loop will repeat
        } else {
            isUnique = 1; // ID is unique, loop will end
        }

    } while (isUnique == 0); // Loop until a unique ID is given

    printf("Enter Book Name: ");
    fgets(newBook.bookName, 100, stdin);
    strtok(newBook.bookName, "\n");

    printf("Enter Author Name: ");
    fgets(newBook.authorName, 100, stdin);
    strtok(newBook.authorName, "\n");

    printf("Enter Publisher Name: ");
    fgets(newBook.publisherName, 100, stdin);
    strtok(newBook.publisherName, "\n");

    printf("Enter Cost: ");
    while (scanf("%f", &newBook.cost) != 1) {
        printf("Invalid input. Enter a number: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    printf("Enter Quantity: ");
    while (scanf("%d", &newBook.quantity) != 1) {
        printf("Invalid input. Enter a number: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    printf("Enter Sold: ");
     while (scanf("%d", &newBook.sold) != 1) {
        printf("Invalid input. Enter a number: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    printf("Enter Rating (1.0-5.0): ");
    while (scanf("%f", &newBook.rating) != 1 || newBook.rating < 1.0 || newBook.rating > 5.0) {
        printf("Invalid input. Enter a number between 1.0 and 5.0: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    printf("Enter a brief Opinion: ");
    fgets(newBook.opinion, 200, stdin);
    strtok(newBook.opinion, "\n");

    fp = fopen(FILENAME, "a");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", FILENAME);
        return;
    }

    // Write the new book data to the file
    fprintf(fp, "%d %s %s %s\n%f %d %d %f %s\n",
            newBook.id,
            newBook.bookName,
            newBook.authorName,
            newBook.publisherName,
            newBook.cost,
            newBook.quantity,
            newBook.sold,
            newBook.rating,
            newBook.opinion);

    fclose(fp);

    printf("\nBook record added successfully!\n");
}
// Function to display all book records
void displayAllBooks() {
    FILE *fp;
    struct Book tempBook;
    int count = 0;

    printf("\n--- All Book Records ---\n");

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No records found. Add a book first.\n");
        return;
    }

    // Read and display all records
    while (fscanf(fp, "%d %[^\n] %[^\n] %[^\n] %f %d %d %f %[^\n]\n",
                  &tempBook.id,
                  tempBook.bookName,
                  tempBook.authorName,
                  tempBook.publisherName,
                  &tempBook.cost,
                  &tempBook.quantity,
                  &tempBook.sold,
                  &tempBook.rating,
                  tempBook.opinion) != EOF)
    {
        printf("----------------------------------\n");
        printf("ID       : %d\n", tempBook.id);
        printf("Name     : %s\n", tempBook.bookName);
        printf("Author   : %s\n", tempBook.authorName);
        printf("Publisher: %s\n", tempBook.publisherName);
        printf("Cost     : %.2f\n", tempBook.cost);
        printf("Quantity : %d\n", tempBook.quantity);
        printf("Sold     : %d\n", tempBook.sold);
        printf("Rating   : %.1f\n", tempBook.rating);
        printf("Opinion  : %s\n", tempBook.opinion);
        count++;
    }

    fclose(fp);

    if (count == 0) {
        printf("No records found in the file.\n");
    } else {
        printf("----------------------------------\n");
        printf("Total records displayed: %d\n", count);
    }
}

// Function to search for a book by ID or Name
void searchBook() {
    FILE *fp;
    struct Book tempBook;
    int searchChoice, searchId, found = 0;
    char searchName[100];

    printf("\n--- Search Book ---\n");
    printf("1. Search by ID\n");
    printf("2. Search by Book Name\n");
    printf("Enter your choice: ");

    if (scanf("%d", &searchChoice) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No records found to search.\n");
        return;
    }

    if (searchChoice == 1) {
        printf("Enter Book ID to search: ");
        if (scanf("%d", &searchId) != 1) {
            printf("Invalid ID.\n");
            clearInputBuffer();
            fclose(fp);
            return;
        }
        clearInputBuffer();

        while (fscanf(fp, "%d %[^\n] %[^\n] %[^\n] %f %d %d %f %[^\n]\n",
                      &tempBook.id, tempBook.bookName, tempBook.authorName,
                      tempBook.publisherName, &tempBook.cost, &tempBook.quantity,
                      &tempBook.sold, &tempBook.rating, tempBook.opinion) != EOF)
        {
            if (tempBook.id == searchId) {
                found = 1;
                break;
            }
        }
    }
    else if (searchChoice == 2) {
        printf("Enter Book Name to search: ");
        fgets(searchName, 100, stdin);
        strtok(searchName, "\n");

        while (fscanf(fp, "%d %[^\n] %[^\n] %[^\n] %f %d %d %f %[^\n]\n",
                      &tempBook.id, tempBook.bookName, tempBook.authorName,
                      tempBook.publisherName, &tempBook.cost, &tempBook.quantity,
                      &tempBook.sold, &tempBook.rating, tempBook.opinion) != EOF)
        {
            if (strcmp(tempBook.bookName, searchName) == 0) {
                found = 1;
                break;
            }
        }
    }
    else {
        printf("Invalid search choice.\n");
        fclose(fp);
        return;
    }

    fclose(fp);

    if (found == 1) {
        printf("\n--- Record Found ---\n");
        printf("ID       : %d\n", tempBook.id);
        printf("Name     : %s\n", tempBook.bookName);
        printf("Author   : %s\n", tempBook.authorName);
        printf("Publisher: %s\n", tempBook.publisherName);
        printf("Cost     : %.2f\n", tempBook.cost);
        printf("Quantity : %d\n", tempBook.quantity);
        printf("Sold     : %d\n", tempBook.sold);
        printf("Rating   : %.1f\n", tempBook.rating);
        printf("Opinion  : %s\n", tempBook.opinion);
        printf("--------------------\n");
    } else {
        printf("\nSorry, no record found with that criteria.\n");
    }
}

// Function to update an existing book record
void updateBook() {
    FILE *fp, *tempFp;
    struct Book tempBook;
    int updateId, found = 0;
    char tempFilename[] = "temp.txt";

    printf("\n--- Update Book Record ---\n");
    printf("Enter the Book ID to update: ");
    
    if (scanf("%d", &updateId) != 1) {
        printf("Invalid ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No records found to update.\n");
        return;
    }

    tempFp = fopen(tempFilename, "w");
    if (tempFp == NULL) {
        printf("Error: Could not create temporary file.\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d %[^\n] %[^\n] %[^\n] %f %d %d %f %[^\n]\n",
                  &tempBook.id, tempBook.bookName, tempBook.authorName,
                  tempBook.publisherName, &tempBook.cost, &tempBook.quantity,
                  &tempBook.sold, &tempBook.rating, tempBook.opinion) != EOF)
    {
        if (tempBook.id == updateId) {
            found = 1;
            printf("\n--- Record Found (ID: %d). Enter new data: ---\n", tempBook.id);
            
            tempBook.id = updateId; // Keep the same ID

            printf("Enter NEW Book Name (current: %s): ", tempBook.bookName);
            fgets(tempBook.bookName, 100, stdin);
            strtok(tempBook.bookName, "\n");

            printf("Enter NEW Author Name (current: %s): ", tempBook.authorName);
            fgets(tempBook.authorName, 100, stdin);
            strtok(tempBook.authorName, "\n");

            printf("Enter NEW Publisher Name (current: %s): ", tempBook.publisherName);
            fgets(tempBook.publisherName, 100, stdin);
            strtok(tempBook.publisherName, "\n");

            printf("Enter NEW Cost (current: %.2f): ", tempBook.cost);
            while (scanf("%f", &tempBook.cost) != 1) {
                printf("Invalid input. Enter a number: ");
                clearInputBuffer();
            }
            clearInputBuffer();

            printf("Enter NEW Quantity (current: %d): ", tempBook.quantity);
            while (scanf("%d", &tempBook.quantity) != 1) {
                printf("Invalid input. Enter a number: ");
                clearInputBuffer();
            }
            clearInputBuffer();
            
            printf("Enter NEW Sold (current: %d): ", tempBook.sold);
            while (scanf("%d", &tempBook.sold) != 1) {
                printf("Invalid input. Enter a number: ");
                clearInputBuffer();
            }
            clearInputBuffer();

            printf("Enter NEW Rating (1.0-5.0) (current: %.1f): ", tempBook.rating);
            while (scanf("%f", &tempBook.rating) != 1 || tempBook.rating < 1.0 || tempBook.rating > 5.0) {
                printf("Invalid input. Enter a number between 1.0 and 5.0: ");
                clearInputBuffer();
            }
            clearInputBuffer();
            
            printf("Enter NEW Opinion (current: %s): ", tempBook.opinion);
            fgets(tempBook.opinion, 200, stdin);
            strtok(tempBook.opinion, "\n");

            fprintf(tempFp, "%d %s %s %s\n%f %d %d %f %s\n",
                    tempBook.id, tempBook.bookName, tempBook.authorName,
                    tempBook.publisherName, tempBook.cost, tempBook.quantity,
                    tempBook.sold, tempBook.rating, tempBook.opinion);
            
            printf("\nRecord updated successfully!\n");
        }
        else {
            // Write original data to temp file
            fprintf(tempFp, "%d %s %s %s\n%f %d %d %f %s\n",
                    tempBook.id, tempBook.bookName, tempBook.authorName,
                    tempBook.publisherName, tempBook.cost, tempBook.quantity,
                    tempBook.sold, tempBook.rating, tempBook.opinion);
        }
    }

    fclose(fp);
    fclose(tempFp);

    if (found == 1) {
        remove(FILENAME);
        rename(tempFilename, FILENAME);
    } else {
        remove(tempFilename);
        printf("\nSorry, no record found with ID: %d. No changes made.\n", updateId);
    }
}

// Function to delete a book record
//
void deleteBook() {
    FILE *fp, *tempFp;
    struct Book tempBook;
    int deleteId, found = 0;
    char tempFilename[] = "temp.txt";

    printf("\n--- Delete Book Record ---\n");
    printf("Enter the Book ID to delete: ");
    
    if (scanf("%d", &deleteId) != 1) {
        printf("Invalid ID.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    fp = fopen(FILENAME, "r");
    if (fp == NULL) {
        printf("No records found to delete.\n");
        return;
    }

    tempFp = fopen(tempFilename, "w");
    if (tempFp == NULL) {
        printf("Error: Could not create temporary file.\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d %[^\n] %[^\n] %[^\n] %f %d %d %f %[^\n]\n",
                  &tempBook.id, tempBook.bookName, tempBook.authorName,
                  tempBook.publisherName, &tempBook.cost, &tempBook.quantity,
                  &tempBook.sold, &tempBook.rating, &tempBook.opinion) != EOF)
    {
        if (tempBook.id == deleteId) {
            found = 1;
            printf("\nRecord with ID %d found and will be deleted.\n", deleteId);
            // Do not write this record to the temp file
        }
        else {
            // Write the record to the temp file
            fprintf(tempFp, "%d %s %s %s\n%f %d %d %f %s\n",
                    tempBook.id, tempBook.bookName, tempBook.authorName,
                    tempBook.publisherName, tempBook.cost, tempBook.quantity,
                    tempBook.sold, tempBook.rating, tempBook.opinion);
        }
    }

    fclose(fp);
    fclose(tempFp);

    if (found == 1) {
        remove(FILENAME);
        rename(tempFilename, FILENAME);
        printf("\nRecord deleted successfully!\n");
    } else {
        remove(tempFilename);
        printf("\nSorry, no record found with ID: %d. No changes made.\n", deleteId);
    }
}
