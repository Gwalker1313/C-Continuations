#include <stdio.h>
#include <stdlib.h>

typedef enum
{
    DoneK = 0,
    MergeSecondK = 1,
    DoMergeK = 3
} Tag;

typedef struct Continuation
{
    Tag tag;
    struct Continuation* next_k;
    int* array;
    int length;
} Continuation;

void free_cont(struct Continuation* cont)
{
    while (cont)
    {
        struct Continuation* n = cont->next_k;
        free(cont);
        cont = n;
    }
}

int* merge(int* lhs, int lhs_length, int* rhs, int rhs_length);
int* continue_merge(struct Continuation* cont, int* value, int length);
int* divide(int* unsorted, int length, struct Continuation* cont);

int* merge(int* lhs, int lhs_length, int* rhs, int rhs_length)
{
    int* merged = (int*)malloc((lhs_length + rhs_length) * sizeof(int));
    int i = 0;
    int j = 0;
    int merged_index = 0;

    while (i < lhs_length && j < rhs_length)
    {
        if (lhs[i] <= rhs[j])
        {
            merged[merged_index] = lhs[i];
            i += 1;
        }
        else
        {
            merged[merged_index] = rhs[j];
            j += 1;
        }
        merged_index += 1;
    }
    while (i < lhs_length)
    {
        merged[merged_index] = lhs[i];
        i += 1;
        merged_index += 1;
    }
    while (j < rhs_length)
    {
        merged[merged_index] = rhs[j];
        j += 1;
        merged_index += 1;
    }

    return merged;
}

int* continue_merge(struct Continuation* cont, int* value, int length)
{
    if (cont == NULL)
    {
        return value;
    }
    switch (cont->tag)
    {
    case DoneK:
        free_cont(cont);
        return value;
    case MergeSecondK:
    {
        struct Continuation* next_k = (Continuation*)malloc(sizeof(Continuation));
        next_k->tag = DoMergeK;
        next_k->next_k = cont->next_k;
        next_k->array = value;
        next_k->length = length;
        return divide(cont->array, cont->length, next_k);
    }
    case DoMergeK:
    {
        int* merged = merge(cont->array, cont->length, value, length);
        return continue_merge(cont->next_k, merged, cont->length + length);
    }
    }
}

int* divide(int* unsorted, int length, struct Continuation* cont)
{
    if (length == 1)
    {
        return continue_merge(cont, unsorted, 1);
    }
    else
    {
        int mid = length / 2;
        int* lhs = unsorted;
        int* rhs = unsorted + mid;
        struct Continuation* next_k = (Continuation*)malloc(sizeof(Continuation));
        next_k->tag = MergeSecondK;
        next_k->next_k = cont;
        next_k->array = rhs;
        next_k->length = (length - mid);
        return divide(lhs, mid, next_k);
    }
}

int* merge_sort(int* src, int length)
{
    printf("Sorting %i elements.\n", length);
    struct Continuation* cont = (Continuation*)malloc(sizeof(Continuation));
    cont->tag = DoneK;
    cont->next_k = NULL;
    cont->array = src;
    cont->length = length;
    return divide(src, length, cont);
}

int main()
{
    // int length = rand();
    int length = 29;
    int* src = (int*)malloc(length * sizeof(int));
    for (int i = 0; i < length; i++)
    {
        src[i] = length - i;
    }
    printf("\ninput: [");
    for (int i = 1; i < length; i++)
    {
        printf("%i, ", src[i - 1]);
    }
    printf("%i]\n", src[length - 1]);
    int* sorted = merge_sort(src, length);
    // Correctness check
    int wrong = 0;
    printf("output: [");
    for (int i = 1; i < length; i++)
    {
        printf("%i, ", sorted[i - 1]);
        if (sorted[i - 1] > sorted[i])
        {
            wrong = 1;
        }
    }
    printf("%i]\n\n", sorted[length - 1]);
    if (wrong)
    {
        printf("Incorrect ordering of elements\n\n");
    }

    free(src);
    free(sorted);

    return 0;
}