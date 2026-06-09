#include "so_long.h"

void	tab_append(char ***map, char *line)
{
	char	**newtab;
	int		len;

	if ((*map) == NULL)
	{
		*map = malloc(sizeof(char *) * 2);
		if (*map == NULL)
			return (ft_error("Malloc failed"));
		(*map)[0] = ft_strdup(line);
		(*map)[1] = NULL;
		return ;
	}
	len = tab_len(*map);
	newtab = ft_realloc(*map, sizeof(char *) * len, sizeof(char *) * (len + 2));
	if (!newtab)
	{
		ft_error("Realloc failed");
		return ;
	}
	*map = newtab;
	(*map)[len] = ft_strdup(line);
	(*map)[len + 1] = NULL;
}

void	*ft_realloc(void *ptr, size_t old_size, size_t new_size)
{
	void	*new_ptr;

	new_ptr = malloc(new_size);
	if (!new_ptr)
		return (NULL);
	if (ptr)
	{
		ft_memcpy(new_ptr, ptr, old_size);
		free(ptr);
	}
	return (new_ptr);
}
