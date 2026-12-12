/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   min_heap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlopez-g <xlopez-g@student.42urduliz.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 14:19:10 by xlopez-g          #+#    #+#             */
/*   Updated: 2026/12/11 16:33:18 by xlopez-g         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	shift_up(t_min_heap *heap)
{
	t_heap_node	*node;
	t_heap_node	temp;
	t_heap_node	*parent;
	size_t		position;

	position = heap->size - 1;
	node = &heap->data[position];
	while (position > 0)
	{
		parent = &heap->data[(position - 1) / 2];
		if (parent->priority <= node->priority)
			break ;
		temp = *parent;
		*parent = *node;
		*node = temp;
		position = (position - 1) / 2;
		node = &heap->data[position];
	}
}

void	heap_push(t_min_heap *heap, t_heap_node node)
{
	if (!heap || heap->size >= heap->capacity)
		return ;
	heap->data[heap->size] = node;
	heap->size++;
	shift_up(heap);
}

void	shift_down(t_min_heap *heap, size_t position)
{
	t_heap_node	*node;
	t_heap_node	temp;
	size_t		left;
	size_t		right;
	size_t		smallest;

	node = &heap->data[position];
	while (position < heap->size)
	{
		left = 2 * position + 1;
		right = 2 * position + 2;
		smallest = position;
		if (left < heap->size && (heap->data[left].priority < node->priority))
			smallest = left;
		if (right < heap->size
			&& (heap->data[right].priority < heap->data[smallest].priority))
			smallest = right;
		if (smallest == position)
			break ;
		temp = heap->data[position];
		heap->data[position] = heap->data[smallest];
		heap->data[smallest] = temp;
		position = smallest;
		node = &heap->data[position];
	}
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

t_heap_node	heap_first(t_min_heap *heap)
{
	if (heap->size == 0)
		return ((t_heap_node){-1, 0});
	else
		return (heap->data[0]);
}
