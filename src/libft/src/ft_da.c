/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_da.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razaccar <razaccar@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 05:21:41 by razaccar          #+#    #+#             */
/*   Updated: 2026/07/19 05:42:58 by razaccar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int ft_da(void **items, size_t *capacity, size_t elem_size,
          size_t expected_capacity)
{
    void    *new_items;
    size_t  new_capacity;

    if (expected_capacity <= *capacity)
        return (1);

    if (*capacity == 0)
        new_capacity = DA_INIT_CAP;
    else
        new_capacity = *capacity * 2;

    while (new_capacity < expected_capacity)
        new_capacity *= 2;

    new_items = malloc(new_capacity * elem_size);
    if (!new_items)
        return (0);
    if (*items)
    {
        ft_memcpy(new_items, *items, (*capacity) * elem_size);
        free(*items);
    }
    *items = new_items;
    *capacity = new_capacity;
    return (1);
}
