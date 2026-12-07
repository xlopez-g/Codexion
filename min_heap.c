/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   min_heap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:19:10 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/05 17:59:43 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "codexion.h"

void shift_up(t_min_heap *heap)
{
	t_heap_node *node;
	t_heap_node temp;
	t_heap_node	*parent;
	size_t		position;
	
	position = heap->size - 1;
	node = &heap->data[position];
	while (position > 0)
	{
		parent = &heap->data[(position - 1) / 2];
		if (parent->priority <= node->priority)
			break;
		temp = *parent;
		*parent = *node;
		*node = temp;
		position = (position - 1) / 2;
		node = &heap->data[position];
	}
}

void    heap_push(t_min_heap *heap, t_heap_node node)
{
	heap->data[heap->size] = node;
	heap->size++;
	shift_up(heap);
}

void	shift_down(t_min_heap *heap, size_t position)
{
	t_heap_node *node;
	t_heap_node temp;
	size_t		left_index;
	size_t		right_index;
	size_t		smallest_index;

	node = &heap->data[position];
	while (position < heap->size)
	{
		left_index = 2 * position + 1;
		right_index = 2 * position + 2;
		smallest_index = position;
		if (left_index < heap->size && heap->data[left_index].priority < node->priority)
			smallest_index = left_index;
		if (right_index < heap->size && heap->data[right_index].priority < heap->data[smallest_index].priority)
			smallest_index = right_index;
		if (smallest_index == position)
			break;
		temp = heap->data[position];
		heap->data[position] = heap->data[smallest_index];
		heap->data[smallest_index] = temp;
		position = smallest_index;
		node = &heap->data[position];
	}
}

t_heap_node	pop_first(t_min_heap *heap)
{
	t_heap_node result;
	
	if (heap->size == 0)
		return ((t_heap_node){-1, 0});
	result = heap->data[0];
	heap->size--;
	if (heap->size > 0)
	{
		heap->data[0] = heap->data[heap->size];
		shift_down(heap, 0);
	}
	return (result);
}

t_heap_node	first_in_heap(t_min_heap *heap)
{
	if (heap->size == 0)
		return ((t_heap_node){-1, 0});
	else
		return(heap->data[0]);
}

/*
int	*organize_mean_heap(int *list, int len)
{
	int	i;
	int	j;
	int	temp;

	i = 0;
	while (i < len)
	{
		if (list[i] > list[2 * i + 1] && (2 * i + 1) < len)
		{
			temp = list[i];
			list[i] = list[2 * i + 1];
			list[2 * i + 1] = temp;
		}
		if (list[i] > list[2 * i + 2] && (2 * i + 2) < len)
		{
			temp = list[i];
			list[i] = list[2 * i + 2];
			list[2 * i + 2] = temp;
		}
		i++;
	}
	return (&list[0]);
}
*/
/*
void heapify(int *heap, int len, int i)
{

}


int	pop_heap(int *list, int len)
{
	int	i;
	int	result;
	int	next_min;

	i = 0;
	result = list[0];
	if (list[2 * i + 1] <= list[2 * i + 2])
		next_min = 2 * i + 1;
	else
		next_min = 2 * i * 2;
}

int	*organize_mean_heap(int *list, int len)
{
    int index;
    int temp;
    int i;
    int left;
    int right;
    int j;

    index = len / 2 - 1;
    
	i = index;
	while (i >= 0)
	{
        left = list[2 * i + 1];
        right = list[2 * i + 2];
        j = 0;
		if (list[i] > left && right >= left)
		{
			temp = list[i];
			list[i] = list[2 * i + 1];
			list[2 * i + 1] = temp;
        }
		else if (list[i] > right && left > right)
		{
			temp = list[i];
			list[i] = list[2 * i + 2];
			list[2 * i + 2] = temp;
		}
		i--;
	}
	return (&list[0]);
}
int main(void)
{
    int *result;
    int list[] = {9, 4, 7, 1, 3, 8, 2};

    result = organize_mean_heap(&list[0], 7);
    int i= 0;
    while (i<7)
    {
        printf("%d\n", list[i]);
        i++;
    }
    return (0);
}
*/