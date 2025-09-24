#include "../core/header.h"



void    free_list(t_list **list)
{
        t_list  *tmp;

        if (list == NULL || *list == NULL)
		return ;
        while(*list)
        {
                tmp = (*list)->next;
                if((*list)->content)
                {
                        free((*list)->content);
                        (*list)->content = NULL;
                }
                free(*list);
                *list = tmp;
        }
        *list = NULL;
}

void	*add_list(t_list **head, size_t size)
{
	t_list	*new_node;
	t_list	*current;

	new_node = ft_calloc(1, sizeof(t_list));
	if (!new_node)
		return (NULL);
	new_node->content = ft_calloc(1, size);
	if (!new_node->content)
	{
                free(new_node);
		return (NULL);
	}
	new_node->next = NULL;
	if (*head == NULL)
		*head = new_node;
	else
	{
		current = *head;
		while (current->next)
			current = current->next;
		current->next = new_node;
	}
        return (new_node->content);
}

void  *ft_malloc(size_t size, int flag)
{
        static  t_list  *list;

        if(flag == 0)
                return (add_list(&list, size));
        else if(flag == -1)
                free_list(&list);
        return (NULL);
}