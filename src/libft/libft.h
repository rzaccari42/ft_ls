/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: razaccar <razaccar@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/18 17:40:25 by razaccar          #+#    #+#             */
/*   Updated: 2026/07/19 16:37:11 by razaccar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <stdlib.h>
# include <unistd.h>


// C STANDARD LIBRARY REIMPLEMENTATIONS ----------------------------------------
//
int		ft_isalpha(int c);
int		ft_isdigit(int c);
int		ft_isalnum(int c);
int		ft_isascii(int c);
int		ft_isprint(int c);
size_t	ft_strlen(const char *s);
void*   ft_memset(void *b, int c, size_t len);
void	ft_bzero(void *s, size_t n);
void*   ft_memcpy(void *dst, const void *src, size_t n);
void*   ft_memmove(void *dst, const void *src, size_t len);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);
size_t	ft_strlcat(char *dst, const char *src, size_t dstsize);
int		ft_toupper(int c);
int		ft_tolower(int c);
char*   ft_strchr(const char *s, int c);
char*   ft_strrchr(const char *s, int c);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
void*   ft_memchr(const void *s, int c, size_t n);
int		ft_memcmp(const void *s1, const void *s2, size_t n);
char*   ft_strnstr(const char *haystack, const char *needle, size_t len);
int		ft_atoi(const char *str);
void*   ft_calloc(size_t count, size_t size);
char*   ft_strdup(const char *s1);
char*   ft_substr(char const *s, unsigned int start, size_t len);
char*   ft_strjoin(const char *s1, const char *s2);
char*   ft_strtrim(char const *s1, const char *set);
char**  ft_split(const char *s, char c);
char*   ft_itoa(int n);
char*   ft_strmapi(char const *s, char (*f)(unsigned int, char));
void	ft_striteri(char *s, void (*f)(unsigned int, char *));
void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *s, int fd);
void	ft_putendl_fd(char *s, int fd);
void	ft_putnbr_fd(int n, int fd);

int		ft_printf(const char *input, ...);

// LINKED LIST -----------------------------------------------------------------
//
typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}					t_list;

t_list* ft_lstnew(void *content);
void	ft_lstadd_front(t_list **lst, t_list *new);
int		ft_lstsize(t_list *lst);
t_list* ft_lstlast(t_list *lst);
void	ft_lstadd_back(t_list **lst, t_list *new);
void	ft_lstdelone(t_list *lst, void (*del)(void *));
void	ft_lstclear(t_list **lst, void (*del)(void *));
void	ft_lstiter(t_list *lst, void (*f)(void *));
t_list* ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *));

// DYNAMIC ARRAY ---------------------------------------------------------------
//
// dynamic array structure definition :
//  struct da {
//      void    *items; /* any type */
//      size_t  count; 
//      size_t  capacity; 
//  };
# ifndef DA_INIT_CAP
#  define DA_INIT_CAP 42
# endif

int ft_da(void **items, size_t *capacity, size_t elem_size,
          size_t expected_capacity);

# define DA_APPEND(da, item)                                \
    do {                                                    \
        if (!ft_da((void **)&(da)->items, &(da)->capacity,  \
                   sizeof(*(da)->items), (da)->count + 1))  \
            return (0);                                     \
        (da)->items[(da)->count++] = (item);                \
        return (1);                                         \
    } while (0)

# define DA_FREE(da)                                     \
    do {                                                    \
        free((da)->items);                                  \
        (da)->items = NULL;                                 \
        (da)->count = 0;                                    \
        (da)->capacity = 0;                                 \
    } while (0)

#endif
