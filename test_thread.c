/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_thread.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mny-aro- <mny-aro-@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 13:32:37 by mny-aro-          #+#    #+#             */
/*   Updated: 2026/12/25 17:31:39 by mny-aro-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <pthread.h>

void *say_hello(void *arg)
{
    printf("Hello from thread !\n");
    return (NULL);
}

int main(void)
{
    pthread_t thread;
    
    pthread_create(&thread, NULL, say_hello, NULL);
    pthread_join(thread, NULL);
    
    printf("End of the main program.\n");
    return (0);
}
