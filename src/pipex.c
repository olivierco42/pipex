/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olcoste <olcoste@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/10 15:45:52 by olcoste           #+#    #+#             */
/*   Updated: 2023/09/01 15:11:53 by olcoste          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/pipex.h"

int	ft_fd1(t_struct *structure)
{
	if (dup2(structure->fd1, STDIN_FILENO) == -1)
	{
		perror("dup2 1");
		return (-1);
	}
	if (dup2(structure->pipefd[1], STDOUT_FILENO) == -1)
	{
		perror("dup2 2");
		return (-1);
	}
	close(structure->pipefd[0]);
	close(structure->pipefd[1]);
	close(structure->fd1);
	close(structure->fd2);
	structure->cmd = ft_split_sup(structure->argv[2], ' ');
	if (ft_path(structure, 2) == -1)
		return (-1);
	if (execve(structure->env_path_line, structure->cmd,
			structure->env) == -1)
	{
		perror ("execve");
		return (-1);
	}
	return (0);
}

int	ft_fd2(t_struct *structure)
{
	close (structure->pipefd[1]);
	if (dup2(structure->pipefd[0], STDIN_FILENO) == -1)
	{
		perror("dup2 3");
		return (-1);
	}
	close(structure->pipefd[0]);
	if (dup2(structure->fd2, STDOUT_FILENO) == -1)
	{
		perror("dup2 4");
		return (-1);
	}
	close(structure->fd2);
	structure->cmd = ft_split_sup(structure->argv[3], ' ');
	if (ft_path(structure, 3) == -1)
		return (-1);
	if (execve(structure->env_path_line, structure->cmd,
			structure->env) == -1)
	{
		perror ("execve");
		return (-1);
	}
	return (0);
}

int	ft_call_child(t_struct *structure)
{
	structure->pid1 = fork();
	if (structure->pid1 == -1)
	{
		perror("fork");
		return (-1);
	}
	if (structure->pid1 == 0)
		if (ft_fd1(structure) == -1)
			return (-1);
	close(structure->pipefd[1]);
	close(structure->fd1);
	structure->pid2 = fork();
	if (structure->pid2 == -1)
	{
		perror("fork");
		return (-1);
	}
	if (structure->pid2 == 0)
		if (ft_fd2(structure) == -1)
			return (-1);
	close(structure->pipefd[0]);
	close(structure->fd2);
	return (0);
}

int	main(int argc, char **argv, char **env)
{
	t_struct	structure;

	if (argc != 5)
	{
		ft_printf("	 ERROR\nfile1 cmd1 | cmd2 > file2\n");
		return (-1);
	}
	if (ft_assign_arg_defaut(&structure, argv, env) == -1)
		return (ft_clean_exit(&structure));
	if (pipe(structure.pipefd) == -1)
	{
		perror("pipe");
		return (ft_clean_exit(&structure));
	}
	if (ft_call_child(&structure) == -1)
		return (ft_clean_exit(&structure));
	return (main_sup(structure));
}

/****************************************/
/*				PROBLEME				*/
/****************************************/

/*valgrind dans cmd "" ""							OK */
/*mauvaise fermeture pipe valagrind flag a trouver 	OK */
/*ne pas cree de fichier 1 (lecture) 				OK */
/*mettre plus de message d erreurs					   */
/*dans le cas ou l environnement est abasent		   */
