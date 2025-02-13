/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_pipex_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zbouchra <zbouchra@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 20:33:08 by zbouchra          #+#    #+#             */
/*   Updated: 2025/02/13 18:37:32 by zbouchra         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex_bonus.h"

int	count_words(char const *s, char c)
{
	int	i;
	int	count;
	int	in_word;

	i = 0;
	count = 0;
	in_word = 0;
	while (s[i])
	{
		if (s[i] != c && s[i] != '\t' && in_word == 0)
		{
			count++;
			in_word = 1;
		}
		else if (s[i] == c || s[i] == '\t')
			in_word = 0;
		i++;
	}
	return (count);
}

void	free_arr(char **str, int i)
{
	while (i >= 0)
		free(str[i--]);
	free(str);
}

char	**split_string(int a, char c, char **str, char *s)
{
	int	i;
	int	j;
	int	k;
	int	f;

	i = 0;
	while (i < a)
	{
		k = 0;
		j = 0;
		f = 0;
		while (s[k] && (s[k] == c || s[k] == '\t'))
			k++;
		while (s[j + k] && s[j + k] != c && s[k + j] != '\t')
			j++;
		str[i] = ft_substr(s, k, j);
		if (!str[i])
		{
			free_arr(str, i);
			return (NULL);
		}
		s = &s[j + k];
		i++;
	}
	return (str);
}

char	**ft_split_pipex(char const *s, char c)
{
	char **str;
	int count;

	if (!s || !*s)
		return (NULL);
	count = count_words(s, c);
	str = (char **)malloc((count + 1) * sizeof(char *));
	if (!str)
		return (NULL);
	if (!split_string(count, c, str, (char *)s))
		return (NULL);
	str[count] = NULL;
	return (str);
}