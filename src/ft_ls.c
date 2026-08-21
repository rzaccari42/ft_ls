/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razaccar <razaccar@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/26 05:03:45 by razaccar          #+#    #+#             */
/*   Updated: 2026/08/21 13:02:37 by razaccar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "libft.h"
#include "ft_ls.h"

static bool is_option(char *arg)
{
    if (ft_strlen(arg) < 2)
        return false;
    if (arg[0] != '-')
        return false;

    int i = 1;
    while (arg[i]) {
        if (!ft_strchr("lratR", arg[i++]))
            return false;
    }
    return true;
}

static void parse_cmd(int ac, char **av, char ***paths, unsigned int *options)
{
    if (ac > 1)
        *paths = ft_calloc(ac, sizeof(char*));
    else {
        *paths = ft_calloc(ac + 1, sizeof(char*));
        *paths[0] = malloc(2 * sizeof(char));
        ft_strlcpy(*paths[0], ".", 2);
    }

    *options = 0;
    int i = 1;
    int j = 0;
    int k = 0;
    while (av[i]) {
        if (is_option(av[i])) {
            j = 0;
            while (av[i][j]) {
                switch (av[i][j]) {
                case 'l':
                    *options |= OPT_LONG;
                    break;
                case 'r':
                    *options |= OPT_REVERSE;
                    break;
                case 'a':
                    *options |= OPT_ALL;
                    break;
                case 't':
                    *options |= OPT_TIME;
                    break;
                case 'R':
                    *options |= OPT_RECURSIVE;
                    break;
                default:
                    break;
                }
                j++;
            }
        }
        else 
            *paths[k++] = ft_strdup(av[i]);
        i++;
    }
}

void walk_tree(char *path, t_option options)
{
    t_entries *entries;
    char **dirs;
    
    entries = entries_init();
    if (!entries) return;
    entries_read(entries, path, options);
    if (!entries) return;
    entries_list(entries, options);

    dirs = entries_get_dirs(entries);
	for (size_t i = 0; dirs[i]; i++)
		walk_tree(dirs[i], options);

    entries_free(entries);
    free(dirs);
}

int main(int ac, char **av)
{
    char        **paths;
    t_option    options;

    parse_cmd(ac, av, &paths, &options);

    size_t i = 0;
    while (paths[i]) {
        if (options & OPT_RECURSIVE)
            walk_tree(paths[i], options);
        else {
            t_entries *entries;
            entries = entries_init();
            entries_read(entries, paths[i], options);
            entries_list(entries, options);
            entries_free(entries);
        }
        i++;
    }

    i = 0;
    while (paths[i])
        free(paths[i++]);
    free(paths);
}
