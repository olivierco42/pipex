/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lib_modif.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olcoste <olcoste@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/08 12:26:43 by olcoste           #+#    #+#             */
/*   Updated: 2023/09/01 15:02:35 by olcoste          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

int	ft_mal_col(char **argv)
{
	int	i;
	int	count;

	i = 0 ;
	count = 1;
	while (argv[i])
	{
		if (argv[i][0] == '-')
			count++;
		else
			return (count);
		i++;
	}
	return (count);
}

int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	ft_strlen_col(char **s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strjoin_cmd(char *s1, char *s2)
{
	int		i;
	int		y;
	char	*env_path;

	i = 0;
	y = 0;
	while (s2[y] == ' ')
		y++;
	env_path = malloc(sizeof(char) * (ft_strlen (s1) + ft_strlen(&s2[y]) + 2));
	if (!env_path)
		return (NULL);
	while (s1[i])
	{
		env_path[i] = s1[i];
		i++;
	}
	env_path[i++] = '/';
	while (s2[y] && s2[y] != ' ')
	{
		env_path[i] = s2[y];
		i++;
		y++;
	}
	env_path[i] = '\0';
	return (env_path);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	int		i;
	int		x;
	char	*ret;

	i = 0;
	x = 0;
	if (s1 == NULL || s2 == NULL)
		return (NULL);
	ret = malloc(sizeof (char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!(ret))
		return (NULL);
	while (s1[x])
		ret[i++] = s1[x++];
	x = 0;
	while (s2[x])
		ret[i++] = s2[x++];
	ret[i] = '\0';
	return (ret);
}
