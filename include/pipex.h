/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: olcoste <olcoste@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/10 15:46:15 by olcoste           #+#    #+#             */
/*   Updated: 2023/09/01 15:13:21 by olcoste          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H
# include "../printf/printf.h"
# include <fcntl.h>
# include <stdlib.h>
# include <assert.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <sys/wait.h>

typedef struct s_struct
{
	char	**argv;
	int		fd1;
	int		fd2;
	char	*line_path;
	char	**cmd;
	int		pipefd[2];
	pid_t	pid1;
	pid_t	pid2;
	char	**env;
	char	**env_path;
	char	*env_path_line;
}	t_struct;

int		ft_strlen_col(char **s);
int		ft_strlen(const char *s);
int		ft_fd2(t_struct *structure);
int		main_sup(t_struct structure);
int		t_search_path(t_struct *structure);
int		ft_clean_exit(t_struct *structure);
int		ft_path(t_struct *structure, int nb_path);
int		ft_search_path_num(t_struct *structure, int nb_path);
int		ft_assign_arg_defaut(t_struct *structure, char **argv, char **env);
char	*ft_strcpy(const char *s, int c);
char	*ft_strjoin_cmd(char *s1, char *s2);
char	**ft_cmd(char **argv);
char	**ft_split_sup(const char *s, char c);

#endif