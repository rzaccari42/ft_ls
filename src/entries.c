/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entries.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razaccar <razaccar@student.42lausanne.ch>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 19:16:24 by razaccar          #+#    #+#             */
/*   Updated: 2026/08/21 12:20:12 by razaccar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_ls.h"
#include "libft.h"
#include <string.h>
#include <errno.h>
#include <stdbool.h>

static bool	entry_is_hidden(const char *name)
{
	return (name[0] == '.');
}

static bool	entry_is_dot_or_dotdot(const char *name)
{
	return (ft_strncmp(name, ".", 2) == 0
		|| ft_strncmp(name, "..", 3) == 0);
}

static int entry_cmp_name(const t_entry *a, const t_entry *b)
{
    size_t a_len = ft_strlen(a->name);
    size_t b_len = ft_strlen(b->name);
    size_t n = a_len > b_len ? a_len : b_len;

    return ft_strncmp(a->name, b->name, n);
}

static int entry_cmp_mtime(const t_entry *a, const t_entry *b)
{
    time_t a_time = a->status.st_mtime;
    time_t b_time = b->status.st_mtime;
    
    return b_time - a_time;
}

static void entry_swap(t_entry *a, t_entry *b)
{
    t_entry tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}

int entries_append(t_entries *entries, t_entry entry)
{
    DA_APPEND(entries, entry);
}

t_entries* entries_init()
{
    t_entries *entries = ft_calloc(1, sizeof(t_entries));
    if (!entries) {
        ft_printf("error (malloc): %s\n", strerror(errno));
        return NULL;
    }
    return entries;
}

void entries_free(t_entries *entries)
{
    size_t i = 0;
    while (i < entries->count) {
        free(entries->items[i].name);
        free(entries->items[i].path);
        i++;
    }
    DA_FREE(entries);
    free(entries);
    entries = NULL;
}

int entries_read(t_entries *entries, char *path, t_option options)
{
    t_entry entry;

    DIR *dir_stream = opendir(path);
    if (!dir_stream) {
        ft_printf("ft_ls: cannot access '%s': %s\n", path, strerror(errno));
        return 0;
    }

    char *path_trim = ft_strtrim(path, "/");
    char *path_tmp = ft_strjoin(path_trim, "/");
    free(path_trim);

	struct dirent *dirent;
	while ((dirent = readdir(dir_stream))) {
		if (!(options & OPT_ALL) && entry_is_hidden(dirent->d_name))
			continue;
		entry.path = ft_strjoin(path_tmp, dirent->d_name);
		entry.name = ft_strdup(dirent->d_name);
		if (stat(entry.path, &entry.status) == -1) {
            closedir(dir_stream);
            entries_free(entries);
            ft_printf("error (stat): %s: %s\n", entry.name, strerror(errno));
            return 0;
        }
        if (!entries_append(entries, entry)) {
            closedir(dir_stream);
            entries_free(entries);
            ft_printf("error: %s\n", strerror(errno));
            return 0;
        }
    }
    free(path_tmp);
    closedir(dir_stream);
    return 1;
}

void entries_sort(t_entries *entries, entry_cmp cmp)
{
    size_t  i;
    size_t  j;

    if (!entries || !cmp || entries->count < 2)
        return;

    i = 1;
    while (i < entries->count)
    {
        j = i;
        while (j > 0 && cmp(&entries->items[j - 1], &entries->items[j]) > 0)
        {
            entry_swap(&entries->items[j - 1], &entries->items[j]);
            j--;
        }
        i++;
    }
}

void entries_reverse(t_entries *entries)
{
    size_t  left;
    size_t  right;

    if (!entries || entries->count < 2)
        return ;

    left = 0;
    right = entries->count - 1;
    while (left < right)
        entry_swap(&entries->items[left++], &entries->items[right--]);
}

// char **entries_fmt_long(t_entries *entries)
// {
//
// }

void entries_list(t_entries *entries, t_option options)
{
	if (options & OPT_TIME)
		entries_sort(entries, entry_cmp_mtime);
	else
        entries_sort(entries, entry_cmp_name);

    if (options & OPT_REVERSE)
        entries_reverse(entries);

    if (options & OPT_LONG) {}

    size_t i = 0;
    while (i < entries->count) {
        t_entry entry = entries->items[i++];
        ft_printf("%s ", entry.name);
    }
    ft_printf("\n");
}

char **entries_get_dirs(t_entries *entries)
{
    char    **dirs;
    bool    is_dir[entries->count];
    size_t  dir_count = 0;

    size_t i = 0;
	while (i < entries->count) {
		t_entry entry = entries->items[i];
		if ((entry.status.st_mode & S_IFMT) == S_IFDIR
			&& !entry_is_dot_or_dotdot(entry.name)) {
			is_dir[i++] = true;
			dir_count++;
		} else 
            is_dir[i++] = false;
    }
    if (dir_count == 0)
        return NULL;

    dirs = ft_calloc(dir_count + 1,  sizeof(char *));
    i = 0;
    size_t j = 0;
    while (i < entries->count) {
        if (is_dir[i])
            dirs[j++] = entries->items[i].path;
        i++;
    }

    return dirs;
}
