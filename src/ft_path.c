/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_path.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olcoste <olcoste@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/15 13:23:16 by olcoste           #+#    #+#             */
/*   Updated: 2023/09/01 16:37:38 by olcoste          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

int	ft_search_path(t_struct *structure)
{
	int	x;
	int	i;

	x = 0;
	while (structure->env[x])
	{
		if (structure->env[x][0] == 'P' && structure->env[x][1] == 'A' &&
	structure->env[x][2] == 'T' && structure->env[x][3] == 'H')
		{
			i = 0;
			while (structure->env[x][i] != '/')
				i++;
			structure->env_path = ft_split_sup(&structure->env[x][i], ':');
			return (1);
		}
		x++;
	}
	return (-1);
}

int	ft_search_path_num(t_struct *structure, int nb_path)
{
	int		i;
	char	*cmd_bin_path;

	if (structure->env_path == NULL)
		return (-1);
	i = 0;
	while (structure->env_path[i])
	{
		cmd_bin_path = ft_strjoin_cmd(structure->env_path[i],
				structure->argv[nb_path]);
		if (cmd_bin_path == NULL)
			return (-1);
		if (access(cmd_bin_path, F_OK | X_OK) == 0)
		{
			structure->env_path_line = cmd_bin_path;
			return (1);
		}
		free(cmd_bin_path);
		i++;
	}
	return (-1);
}

int	ft_path(t_struct *structure, int nb_path)
{
	if (structure->argv[nb_path][0] != '/')
	{
		if (ft_search_path(structure) == -1)
			ft_clean_exit(structure);
	}
	if (structure->argv[nb_path][0] != '/')
	{
		if (ft_search_path_num(structure, nb_path) == -1)
			return (-1);
	}
	else if (structure->argv[nb_path][0] == '/')
	{
		if (access(structure->argv[nb_path], F_OK | X_OK) < 0)
			return (-1);
		structure->env_path_line = structure->argv[nb_path];
	}
	return (0);
}

int	main_sup(t_struct structure)
{
	int			ret;
	int			exit_status;

	ret = 0;
	exit_status = 0;
	close(structure.pipefd[0]);
	close(structure.pipefd[1]);
	close(structure.fd1);
	close(structure.fd2);
	waitpid(structure.pid1, &ret, 1);
	if (WIFEXITED(ret))
			exit_status = WEXITSTATUS(ret);
	waitpid(structure.pid2, &ret, 1);
	wait(NULL);
	if (WIFEXITED(ret))
			exit_status = WEXITSTATUS(ret);
	ft_clean_exit(&structure);
	return (exit_status);
}
