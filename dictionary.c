// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Number of etters in alphabeth minus 1
const unsigned int N = 26;

// Hash table
node *table[N];

// Words in a dictionary counter
int words_counter = 0;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // Hash the word to obtain its hash value
    int hash_index = hash(word);

    node *cursor = table[hash_index];

    // Search the hash table at the location specified by the word’s hash value
    while (cursor != NULL)
    {
        // If word found
        if (strcasecmp(cursor->word, word) == 0)
        {
            // Return true if the word is found
            return true;
        }
        else
        {
            // Go to the next linked word
            cursor = cursor->next;
        }
    }

    // Return false if no word is found
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    return toupper(word[0]) - 'A';
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // Open the directory file
    FILE *source = fopen(dictionary, "r");

    if (source == NULL)
    {
        printf("Can not open the file!");
        return false;
    }

    // Read each word in the file

    // Store word characters
    char word[LENGTH];

    // Loop through all the words in a file
    while (fscanf(source, "%s", word) != EOF)
    {
        // Add each word to the hash table
        // Create a new node for each word
        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            return NULL;
        }

        // Hash word to obtain a hash value
        int hash_index = hash(word);
        strcpy(n->word, word);
        n->next = NULL;

        // Insert node into hash table at that location
        n->next = table[hash_index];
        table[hash_index] = n;

        // Increase words_counter (size function)
        words_counter++;
    }

    // Close the dictionary file
    fclose(source);

    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    return words_counter;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // Loop through all the buckets
    for (int i = 0; i < N; i++)
    {

        // Create cursor to current linked word
        node *cursor = table[i];

        // Loop till reach the end of linked list
        while (cursor != NULL)
        {
            // Create temporary pointer to cursor
            node *tmp = cursor;

            // Point cursor to the next word in a list
            cursor = cursor->next;
            // Free memory of temporary pointer
            free(tmp);
        }

        // When reach the end of the linked list
        if (cursor == NULL)
        {
            // Free memory of cursor
            free(cursor);
        }
    }

    return true;
}
