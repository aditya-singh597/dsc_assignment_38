#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50
#define RESOURCES 4

/* Structure for disaster location */
typedef struct
{
    int id;
    char name[50];

    int severity;
    int urgency;
    int affected;

    double priority;

    int required[RESOURCES];
    int allocated[RESOURCES];
    int shortage[RESOURCES];

} Location;


/* Structure for Max Heap */
typedef struct
{
    Location data[MAX];
    int size;

} MaxHeap;


/* Structure for Linked List */
typedef struct Resource
{
    int id;
    char name[30];
    int quantity;

    struct Resource *next;

} Resource;


/* Global variables */

const char *resourceNames[RESOURCES] =
{
    "Food Packets",
    "Water Bottles",
    "Medical Kits",
    "Rescue Teams"
};

MaxHeap heap;

Resource *head = NULL;

Location processed[MAX];
int processedCount = 0;


/* Input functions */

int readInt(const char *message, int min, int max)
{
    char line[100];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL)
            exit(0);

        value = strtol(line, &end, 10);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
            end++;

        if (end != line && *end == '\0' &&
            value >= min && value <= max)
            return (int)value;

        printf("Invalid input. Enter a value between %d and %d.\n",
               min, max);
    }
}


void readText(const char *message, char *text, int size)
{
    printf("%s", message);

    if (fgets(text, size, stdin) == NULL)
        exit(0);

    text[strcspn(text, "\n")] = '\0';
}


/* Priority Calculation */

double calculatePriority(int severity, int urgency, int affected)
{
    return (severity * 5) +
           (urgency * 3) +
           (affected / 100.0);
}


/* Max Heap Functions */

void swap(Location *a, Location *b)
{
    Location temp = *a;
    *a = *b;
    *b = temp;
}


int higherPriority(Location a, Location b)
{
    if (a.priority != b.priority)
        return a.priority > b.priority;

    return a.id < b.id;
}


void insertHeap(Location loc)
{
    if (heap.size == MAX)
    {
        printf("Priority queue is full!\n");
        return;
    }

    int i = heap.size;

    heap.data[i] = loc;
    heap.size++;

    while (i > 0)
    {
        int parent = (i - 1) / 2;

        if (higherPriority(heap.data[i],
                           heap.data[parent]))
        {
            swap(&heap.data[i], &heap.data[parent]);
            i = parent;
        }
        else
        {
            break;
        }
    }

    printf("Location inserted successfully.\n");
}


Location extractMax()
{
    Location max = heap.data[0];

    heap.data[0] = heap.data[heap.size - 1];
    heap.size--;

    int i = 0;

    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < heap.size &&
            higherPriority(heap.data[left],
                           heap.data[largest]))
        {
            largest = left;
        }

        if (right < heap.size &&
            higherPriority(heap.data[right],
                           heap.data[largest]))
        {
            largest = right;
        }

        if (largest != i)
        {
            swap(&heap.data[i], &heap.data[largest]);
            i = largest;
        }
        else
        {
            break;
        }
    }

    return max;
}


void displayHeap()
{
    if (heap.size == 0)
    {
        printf("\nNo pending locations.\n");
        return;
    }

    printf("\n--- PENDING DISASTER LOCATIONS ---\n");

    for (int i = 0; i < heap.size; i++)
    {
        printf("\nLocation: %s", heap.data[i].name);
        printf("\nPriority: %.2f\n", heap.data[i].priority);
    }
}


/* Linked List Functions */

void insertResource(int id, char name[], int quantity)
{
    Resource *newNode =
        (Resource *)malloc(sizeof(Resource));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->quantity = quantity;

    newNode->next = head;
    head = newNode;
}


void initializeInventory()
{
    insertResource(4, "Rescue Teams", 20);
    insertResource(3, "Medical Kits", 200);
    insertResource(2, "Water Bottles", 1500);
    insertResource(1, "Food Packets", 1000);
}


Resource *searchResource(int id)
{
    Resource *temp = head;

    while (temp != NULL)
    {
        if (temp->id == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}


void displayInventory()
{
    Resource *temp = head;

    printf("\n--- AVAILABLE RESOURCE INVENTORY ---\n");

    while (temp != NULL)
    {
        printf("%-20s : %d\n",
               temp->name, temp->quantity);

        temp = temp->next;
    }
}


/* Register Disaster Location */

void registerLocation()
{
    if (heap.size == MAX)
    {
        printf("Maximum location capacity reached!\n");
        return;
    }

    Location loc = {0};

    loc.id = readInt("Enter Location ID: ", 1, 1000000);

    readText("Enter Location Name: ", loc.name,
             sizeof(loc.name));

    if (strlen(loc.name) == 0)
    {
        printf("Location name cannot be empty.\n");
        return;
    }

    loc.severity = readInt(
        "Enter Severity (1-10): ", 1, 10);

    loc.urgency = readInt(
        "Enter Urgency (1-10): ", 1, 10);

    loc.affected = readInt(
        "Enter Affected Population: ", 0, 1000000);

    printf("\nEnter Required Resources:\n");

    for (int i = 0; i < RESOURCES; i++)
    {
        char message[100];

        snprintf(message, sizeof(message),
                 "%s: ", resourceNames[i]);

        loc.required[i] = readInt(message, 0, 1000000);
    }

    loc.priority = calculatePriority(
        loc.severity,
        loc.urgency,
        loc.affected
    );

    printf("\nCalculated Priority: %.2f\n", loc.priority);

    insertHeap(loc);
}


/* Resource Allocation */

void allocateResources()
{
    if (heap.size == 0)
    {
        printf("\nNo locations available for allocation.\n");
        return;
    }

    while (heap.size > 0 && processedCount < MAX)
    {
        Location loc = extractMax();

        printf("\nProcessing Location: %s\n", loc.name);

        printf("Priority Score: %.2f\n", loc.priority);

        for (int i = 0; i < RESOURCES; i++)
        {
            Resource *res = searchResource(i + 1);

            if (res == NULL)
                continue;

            if (loc.required[i] <= res->quantity)
            {
                loc.allocated[i] = loc.required[i];
            }
            else
            {
                loc.allocated[i] = res->quantity;
            }

            res->quantity -= loc.allocated[i];

            loc.shortage[i] =
                loc.required[i] - loc.allocated[i];

            printf("%-20s Allocated: %-6d Shortage: %d\n",
                   res->name,
                   loc.allocated[i],
                   loc.shortage[i]);
        }

        processed[processedCount++] = loc;

        printf("Allocation completed for %s.\n", loc.name);
    }

    printf("\nAll pending locations have been processed.\n");
}


/* Allocation Report */

void displayReport()
{
    if (processedCount == 0)
    {
        printf("\nNo allocation records available.\n");
        return;
    }

    printf("\n========== ALLOCATION REPORT ==========\n");

    for (int i = 0; i < processedCount; i++)
    {
        Location loc = processed[i];

        printf("\nLocation: %s\n", loc.name);
        printf("Priority: %.2f\n", loc.priority);

        for (int j = 0; j < RESOURCES; j++)
        {
            printf("%-20s Required: %-6d Allocated: %-6d Shortage: %d\n",
                   resourceNames[j],
                   loc.required[j],
                   loc.allocated[j],
                   loc.shortage[j]);
        }
    }
}


/* Shortage Report */

void displayShortages()
{
    int found = 0;

    printf("\n========== RESOURCE SHORTAGE REPORT ==========\n");

    for (int i = 0; i < processedCount; i++)
    {
        for (int j = 0; j < RESOURCES; j++)
        {
            if (processed[i].shortage[j] > 0)
            {
                printf("%s - %s: %d units\n",
                       processed[i].name,
                       resourceNames[j],
                       processed[i].shortage[j]);

                found = 1;
            }
        }
    }

    if (!found)
        printf("No resource shortages recorded.\n");
}


/* Main Function */

int main()
{
    heap.size = 0;

    initializeInventory();

    int choice;

    printf("============================================\n");
    printf(" ADAPTIVE DISASTER RELIEF RESOURCE ALLOCATION\n");
    printf("============================================\n");

    do
    {
        printf("\n========== MAIN MENU ==========\n");

        printf("1. Register Disaster Location\n");
        printf("2. Display Pending Locations\n");
        printf("3. Allocate Relief Resources\n");
        printf("4. Display Available Resources\n");
        printf("5. Display Allocation Report\n");
        printf("6. Display Resource Shortages\n");
        printf("7. Exit\n");

        choice = readInt("Enter your choice: ", 1, 7);

        switch (choice)
        {
            case 1:
                registerLocation();
                break;

            case 2:
                displayHeap();
                break;

            case 3:
                allocateResources();
                break;

            case 4:
                displayInventory();
                break;

            case 5:
                displayReport();
                break;

            case 6:
                displayShortages();
                break;

            case 7:
                printf("\nExiting the system.\n");
                break;
        }

    } while (choice != 7);

    Resource *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}