#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Attendance 
{
    int studentID;
    char date[15];
    char status[10]; 
    struct Attendance* next;
} Attendance;

Attendance* head = NULL;
Attendance* createNode(int id, char date[], char status[]) 
{
    Attendance* newNode = (Attendance*)malloc(sizeof(Attendance));
    newNode->studentID = id;
    strcpy(newNode->date, date);
    strcpy(newNode->status, status);
    newNode->next = NULL;
    return newNode;
}
void addRecord(int id, char date[], char status[])
{
    Attendance* newNode = createNode(id, date, status);
    if (head == NULL)
    {
        head = newNode;
    } 
    else 
    {
        Attendance* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("Record added successfully!\n");
}
void deleteRecord(int id, char date[]) 
{
    Attendance* temp = head, *prev = NULL;
    while (temp != NULL) 
    {
        if (temp->studentID == id && strcmp(temp->date, date) == 0) 
        {
            if (prev == NULL)
            {
                head = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            printf("Record deleted successfully!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Record not found!\n");
}
void searchRecord(int id, char date[])
{
    Attendance* temp = head;
    while (temp != NULL)
    {
        if (temp->studentID == id && strcmp(temp->date, date) == 0)
        {
            printf("Found: StudentID=%d Date=%s Status=%s\n", temp->studentID, temp->date, temp->status);
            return;
        }
        temp = temp->next;
    }
    printf("Record not found!\n");
}
void displayByDate(char date[])
{
    Attendance* temp = head;
    int found = 0;
    printf("Attendance list for %s:\n", date);
    while (temp != NULL)
    {
        if (strcmp(temp->date, date) == 0)
        {
            printf("StudentID=%d Status=%s\n", temp->studentID, temp->status);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found) printf("No records found!\n");
}
void reverseDisplay(Attendance* node)
{
    if (node == NULL) return;
    reverseDisplay(node->next);
    printf("StudentID=%d Date=%s Status=%s\n", node->studentID, node->date, node->status);
}
Attendance* cloneList()
{
    if (head == NULL) return NULL;
    Attendance* newHead = NULL, *newTail = NULL;
    Attendance* temp = head;
    while (temp != NULL)
    {
        Attendance* newNode = createNode(temp->studentID, temp->date, temp->status);
        if (newHead == NULL)
        {
            newHead = newNode;
            newTail = newNode;
        }
        else
        {
            newTail->next = newNode;
            newTail = newNode;
        }
        temp = temp->next;
    }
    printf("Attendance list cloned successfully!\n");
    return newHead;
}
void displayAll(Attendance* node) 
{
    if (node == NULL) 
    {
        printf("No records to display!\n");
        return;
    }
    while (node != NULL)
    {
        printf("StudentID=%d Date=%s Status=%s\n", node->studentID, node->date, node->status);
        node = node->next;
    }
}

int main()
{
    int choice, id;
    char date[15], status[10];
    Attendance* clonedList = NULL;

    while (1) 
    {
        printf("\n--- Student Attendance Monitoring System ---\n");
        printf("1. Add Attendance Record\n");
        printf("2. Delete Attendance Record\n");
        printf("3. Search Attendance\n");
        printf("4. Display Attendance by Date\n");
        printf("5. Reverse Display\n");
        printf("6. Clone Attendance List\n");
        printf("7. Display All Records\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1:
                printf("Enter Student ID: ");
                scanf("%d", &id);
                printf("Enter Date (DD/MM/YYYY): ");
                scanf("%s", date);
                printf("Enter Status (Present/Absent): ");
                scanf("%s", status);
                addRecord(id, date, status);
                break;
            case 2:
                printf("Enter Student ID to delete: ");
                scanf("%d", &id);
                printf("Enter Date: ");
                scanf("%s", date);
                deleteRecord(id, date);
                break;
            case 3:
                printf("Enter Student ID to search: ");
                scanf("%d", &id);
                printf("Enter Date: ");
                scanf("%s", date);
                searchRecord(id, date);
                break;
            case 4:
                printf("Enter Date: ");
                scanf("%s", date);
                displayByDate(date);
                break;
            case 5:
                printf("Reverse Attendance List:\n");
                reverseDisplay(head);
                break;
            case 6:
                clonedList = cloneList();
                printf("Cloned List:\n");
                displayAll(clonedList);
                break;
            case 7:
                displayAll(head);
                break;
            case 8:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}