/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   min_heap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:19:10 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/16 15:36:08 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	has_higher_prio(t_heap_node a, t_heap_node b)
{
	if (a.priority != b.priority)
		return (a.priority < b.priority);
	return (a.id < b.id);
}

void	shift_up(t_min_heap *heap, size_t position)
{
	t_heap_node	temp;
	size_t		parent;

	while (position > 0)
	{
		parent = (position - 1) / 2;
		if (!has_higher_prio(heap->data[position], heap->data[parent]))
			break ;
		temp = heap->data[parent];
		heap->data[parent] = heap->data[position];
		heap->data[position] = temp;
		position = parent;
	}
}

void	shift_down(t_min_heap *heap, size_t position)
{
	t_heap_node	temp;
	size_t		left;
	size_t		right;
	size_t		smallest;

	while (position < heap->size)
	{
		left = 2 * position + 1;
		right = 2 * position + 2;
		smallest = position;
		if (left < heap->size
			&& has_higher_prio(heap->data[left], heap->data[smallest]))
			smallest = left;
		if (right < heap->size
			&& has_higher_prio(heap->data[right], heap->data[smallest]))
			smallest = right;
		if (smallest == position)
			break ;
		temp = heap->data[position];
		heap->data[position] = heap->data[smallest];
		heap->data[smallest] = temp;
		position = smallest;
	}
}

void	heap_push(t_min_heap *heap, t_heap_node node)
{
	if (!heap || heap->size >= heap->capacity)
		return ;
	heap->data[heap->size] = node;
	heap->size++;
	shift_up(heap, heap->size - 1);
}

t_heap_node	pop_first(t_min_heap *heap)
{
	t_heap_node	result;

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
