/*
** raising
** File description:
** a fonction for my_getnbr
*/


/// @brief Raise nbr to the power of n
/// @param nbr 
/// @param n 
/// @return 
int raising(int nbr, int n)
{
    int i = 1;
    int nb = nbr;

    if (n == 0)
        return (1);
    while (i < n)
    {
        nb *= nbr;
        i++;
    }
    return (nb);
}
