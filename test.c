#include "pipex.h"

int main(int c , char **v)
{
    (void)c;
    char **s = ft_split_pipex("abc '123 098' 'atay'  '' ",' ');
    int i = 0;

    while(s[i])
    {
        ft_printf("|%s|\n",s[i]);
        i++;
    }
}