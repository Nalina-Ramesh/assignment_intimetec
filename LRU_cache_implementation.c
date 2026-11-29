#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 2000

struct Node
{
    int key;
    char data[100];
    struct Node *prev;
    struct Node *next;
};

int capacity = 0;
int current_size = 0;

struct Node *head = NULL;
struct Node *tail = NULL;

struct Node *hash_map[HASH_SIZE];
struct Node TOMBSTONE;
struct Node *DELETED = &TOMBSTONE;

void removeNode(struct Node *node)
{
    if (node->prev != NULL)
    {
        node->prev->next = node->next;
    }
    else
    {
        head = node->next;
    }

    if (node->next != NULL)
    {
        node->next->prev = node->prev;
    }
    else
    {
        tail = node->prev;
    }
}

void addToFront(struct Node *node)
{
    node->prev = NULL;
    node->next = head;

    if (head != NULL)
    {
        head->prev = node;
    }
    head = node;

    if (tail == NULL)
    {
        tail = node;
    }
}

void moveToFront(struct Node *node)
{
    if (node == head)
        return;
    removeNode(node);
    addToFront(node);
}

int hashFunction(int key)
{
    int h = key % HASH_SIZE;
    return (h < 0) ? h + HASH_SIZE : h;
}

struct Node *hashSearch(int key)
{
    int idx = hashFunction(key);
    for (int i = 0; i < HASH_SIZE; i++)
    {
        int probe = (idx + i) % HASH_SIZE;
        if (hash_map[probe] == NULL)
        {
            return NULL;
        }
        if (hash_map[probe] != DELETED && hash_map[probe]->key == key)
        {
            return hash_map[probe];
        }
    }
    return NULL;
}

void hashInsert(struct Node *node)
{
    int idx = hashFunction(node->key);
    for (int i = 0; i < HASH_SIZE; i++)
    {
        int probe = (idx + i) % HASH_SIZE;
        if (hash_map[probe] == NULL || hash_map[probe] == DELETED)
        {
            hash_map[probe] = node;
            return;
        }
    }
}

void hashDelete(int key)
{
    int idx = hashFunction(key);
    for (int i = 0; i < HASH_SIZE; i++)
    {
        int probe = (idx + i) % HASH_SIZE;
        if (hash_map[probe] == NULL)
            return;
        if (hash_map[probe] != DELETED && hash_map[probe]->key == key)
        {
            hash_map[probe] = DELETED;
            return;
        }
    }
}

void createCache(int cap)
{
    capacity = cap;
    current_size = 0;
    head = NULL;
    tail = NULL;
    for (int i = 0; i < HASH_SIZE; i++)
    {
        hash_map[i] = NULL;
    }
}

char *get_data(int token)
{
    struct Node *node = hashSearch(token);
    if (node == NULL)
    {
        return NULL;
    }
    moveToFront(node);
    return node->data;
}

void put_data(int token, char value[])
{
    if (capacity <= 0)
    {
        printf("Invalid capacity!\n");
        return;
    }

    struct Node *existing = hashSearch(token);
    if (existing != NULL)
    {

        strcpy(existing->data, value);
        moveToFront(existing);
        printf("Updated key %d -> %s (Moved to MRU)\n", token, value);
        return;
    }

    if (current_size == capacity)
    {
        struct Node *lru = tail;
        printf("Cache full! Evicting LRU key: %d (%s)\n", lru->key, lru->data);
        removeNode(lru);
        hashDelete(lru->key);
        free(lru);
        current_size--;
    }

    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->key = token;
    strcpy(newNode->data, value);
    newNode->prev = NULL;
    newNode->next = NULL;

    addToFront(newNode);
    hashInsert(newNode);
    current_size++;
    printf("Inserted key %d -> %s\n", token, value);
}

void display_cache()
{
    struct Node *curr = head;
    printf("Cache (MRU -> LRU): ");
    if (curr == NULL)
    {
        printf("[Empty]\n");
        return;
    }
    while (curr != NULL)
    {
        printf("[%d: %s] ", curr->key, curr->data);
        curr = curr->next;
    }
    printf("\n");
}

int main()
{
    int cap;
    printf("Enter the capacity: ");
    scanf("%d", &cap);
    createCache(cap);

    int choice;
    while (1)
    {
        printf("\nOperations that can be performed:\n");
        printf("1. Put data\n");
        printf("2. Get data\n");
        printf("3. Display cache (MRU -> LRU)\n");
        printf("4. Exit\n");
        printf("Enter the choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
        {
            int token;
            char value[100];
            printf("Enter the key that needs to be inserted: ");
            scanf("%d", &token);
            getchar();
            printf("Enter the value that needs to be inserted: ");
            fgets(value, sizeof(value), stdin);
            value[strcspn(value, "\n")] = '\0';
            put_data(token, value);
            break;
        }
        case 2:
        {
            int token;
            printf("Enter the key of the data that you want to get: ");
            scanf("%d", &token);
            char *result = get_data(token);
            if (result == NULL)
            {
                printf("Token not available: NULL\n");
            }
            else
            {
                printf("The data associated with the given token is: %s\n", result);
            }
            break;
        }
        case 3:
        {
            display_cache();
            break;
        }
        case 4:
        {

            struct Node *curr = head;
            while (curr != NULL)
            {
                struct Node *temp = curr;
                curr = curr->next;
                free(temp);
            }
            printf("Exiting...\n");
            return 0;
        }
        default:
        {
            printf("Invalid choice! Please enter 1-4.\n");
            break;
        }
        }
    }
}
