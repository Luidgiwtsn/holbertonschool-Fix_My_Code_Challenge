#include "lists.h"
#include <stdlib.h>

/**
 * delete_dnodeint_at_index - Supprime un nœud à un index donné
 * @head: Double pointeur vers le premier élément de la liste
 * @index: L'index du nœud à supprimer (commence à 0)
 *
 * Return: 1 en cas de succès, -1 en cas d'échec
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
    dlistint_t *current;
    unsigned int p;

    if (head == NULL || *head == NULL)
        return (-1);

    current = *head;

    /* Cas particulier : Suppression du premier nœud (index 0) */
    if (index == 0)
    {
        *head = current->next;
        if (*head != NULL)
            (*head)->prev = NULL;
        free(current);
        return (1);
    }

    /* On navigue avec 'current' sans modifier '*head' */
    p = 0;
    while (p < index && current != NULL)
    {
        current = current->next;
        p++;
    }

    /* Si l'index demandé n'existe pas dans la liste */
    if (current == NULL)
        return (-1);

    /* Reconnexion du nœud précédent vers le nœud suivant */
    if (current->prev != NULL)
        current->prev->next = current->next;

    /* Reconnexion du nœud suivant vers le nœud précédent */
    if (current->next != NULL)
        current->next->prev = current->prev;

    /* Libération de la mémoire en toute sécurité */
    free(current);

    return (1);
}
