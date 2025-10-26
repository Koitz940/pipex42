/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gcassi-d <gcassi-d@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 12:36:47 by gcassi-d          #+#    #+#             */
/*   Updated: 2025/10/20 19:18:26 by gcassi-d         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipes.h"

char	*get_path(char *cmd, char **env)
{
	size_t	i;
	char	**split_paths;
	char	*pathplus;
	char	*path;

	i = 0;
	while (env[i] && !ft_strnstr(env[i], "PATH=", 5))
		i++;
	split_paths = ft_split(env[i] + 5, ':');
	if (!split_paths)
		return (NULL);
	i = -1;
	while (split_paths[++i])
	{
		pathplus = ft_strjoin(split_paths[i], "/");
		path = ft_strjoin(pathplus, cmd);
		free(pathplus);
		if (!access(path, X_OK))
			return (ft_freesplit(split_paths), path);
		free(path);
	}
	ft_freesplit(split_paths);
	write(2, cmd, ft_strlen(cmd));
	write(2, ": Command not found\n", 20);
	return (NULL);
}

void	exec(char *cmd, char **env)
{
	char	*path;
	char	**split_cmd;

	split_cmd = ft_split(cmd, ' ');
	path = get_path(split_cmd[0], env);
	if (!path)
	{
		ft_freesplit(split_cmd);
		free(path);
		return ;
	}
	if (execve(path, split_cmd, env))
	{
		perror(path);
		ft_freesplit(split_cmd);
		free(path);
	}
}

void	child_process(char **argv, char **envp, int *pipe)
{
	int	fd1;

	fd1 = open(argv[1], O_RDONLY, 0777);
	if (fd1 == -1)
	{
		perror(argv[1]);
		exit(1);
	}
	dup2(fd1, STDIN_FILENO);
	dup2(pipe[1], STDOUT_FILENO);
	close(pipe[0]);
	exec(argv[2], envp);
}

void	parent_process(char **argv, char **envp, int *pipe)
{
	int	fd2;

	fd2 = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (fd2 == -1)
	{
		perror(argv[4]);
		exit(1);
	}
	dup2(fd2, STDOUT_FILENO);
	dup2(pipe[0], STDIN_FILENO);
	close(pipe[1]);
	exec(argv[3], envp);
}

int	main(int argc, char **argv, char **envp)
{
	int		fd[2];
	pid_t	pid;

	if (argc != 5)
		return (write(2, "no pipex :D:", ft_strlen("no pipex :D:")));
	if (pipe(fd))
		return (write(2, "no pipe :D:", ft_strlen("no pipe :D:")));
	pid = fork();
	if (pid == -1)
		return (write(2, "no fork :D:", ft_strlen("no fork :D:")));
	else if (pid == 0)
		child_process(argv, envp, fd);
	else if (pid > 0)
	{
		waitpid(pid, NULL, 0);
		parent_process(argv, envp, fd);
	}
	return (0);
}
