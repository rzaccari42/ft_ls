/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ls.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razaccar <razaccar@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/19 03:06:13 by razaccar          #+#    #+#             */
/*   Updated: 2026/08/21 12:21:59 by razaccar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/stat.h>
#include <dirent.h>

typedef unsigned int t_option;
typedef struct s_entry t_entry;
typedef struct s_entries t_entries;
typedef int (*entry_cmp)(const t_entry *a, const t_entry *b);

struct s_entry {
    char        *name;
    char        *path;
    struct stat status;
};

struct s_entries {
    t_entry *items;
    size_t  count;
    size_t  capacity;
};

enum e_option
{
    OPT_LONG = 1 << 0,
    OPT_RECURSIVE = 1 << 1,
    OPT_ALL = 1 << 2,
    OPT_TIME = 1 << 3,
    OPT_REVERSE = 1 << 4
};

int         entries_append(t_entries *entries, t_entry entry);
t_entries*  entries_init();
void        entries_free(t_entries *entries);
int         entries_read(t_entries *entries, char *path, t_option options);
void        entries_sort(t_entries *entries, entry_cmp cmp);
void        entries_reverse(t_entries *entries);
void        entries_list(t_entries *entries, t_option options);
char        **entries_get_dirs(t_entries *entries);
