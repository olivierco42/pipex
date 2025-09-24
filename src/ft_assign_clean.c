/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_assign_clean.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olcoste <olcoste@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/06/01 12:34:50 by olcoste           #+#    #+#             */
/*   Updated: 2023/09/01 15:02:05 by olcoste          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

int	ft_assign_arg_defaut(t_struct *structure, char **argv, char **env)
{
	structure->argv = argv;
	structure->env = env;
	structure->env_path = NULL;
	structure->line_path = NULL;
	structure->env_path_line = NULL;
	structure->cmd = NULL;
	structure->pipefd[0] = -2;
	structure->pipefd[1] = -2;
	structure->fd1 = -2;
	structure->fd2 = -2;
	structure->fd1 = open(argv[1], O_RDONLY);
	if (structure->fd1 == -1)
		return (-1);
	structure->fd2 = open(argv[4], O_RDWR | O_CREAT | O_TRUNC, 0644);
	if (structure->fd2 == -1)
		return (-1);
	return (0);
}

void	ft_clean_exit_sup(t_struct *structure)
{
	int	i;

	i = 0;
	if (structure->fd1 > 0)
		close(structure->fd1);
	if (structure->fd2 > 0)
		close(structure->fd2);
	if (structure->line_path != NULL)
		free(structure->line_path);
	if (structure->cmd != NULL)
	{
		while (structure->cmd[i])
		{
			free(structure->cmd[i]);
			i++;
		}
		free (structure->cmd);
	}
}

int	ft_clean_exit(t_struct *structure)
{
	int	i;

	i = 0;
	ft_clean_exit_sup(structure);
	if (structure->pipefd[0] > 0)
		close(structure->pipefd[0]);
	if (structure->pipefd[1] > 0)
		close(structure->pipefd[1]);
	if (structure->env_path != NULL)
	{
		while (structure->env_path[i])
		{
			free(structure->env_path[i]);
			i++;
		}
		free(structure->env_path);
	}
	if (structure->env_path_line != NULL)
		free(structure->env_path_line);
	return (1);
}
