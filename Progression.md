
# Codexion — Fiche de révision des threads en C

## 1. Processus et threads

Un **processus** est un programme en cours d'exécution.

Un processus peut contenir plusieurs threads.

Un **thread** est un chemin d'exécution indépendant à l'intérieur d'un processus.

Les threads d'un même processus :
- partagent certaines ressources, notamment la mémoire globale et le tas ;
- possèdent chacun leur propre pile d'exécution ;
- peuvent s'exécuter de manière concurrente.

**À retenir :** les threads peuvent travailler indépendamment, mais ils peuvent aussi accéder aux mêmes données.

## 2. Race condition (condition de concurrence)

Une race condition apparaît lorsque plusieurs threads accèdent à une ressource partagée et que le résultat dépend de l'ordre de leurs opérations.

Exemple :

```c
int counter = 0;
```

Deux threads exécutent :

```c
counter = counter + 1;
```

Cette opération comprend conceptuellement :
1. Lire `counter`.
2. Ajouter 1.
3. Écrire le résultat.

Si les opérations s'entremêlent, les deux threads peuvent lire 0 et écrire 1.

Résultat possible : `counter = 1` au lieu de 2.

## 3. Mutex

Un mutex signifie *mutual exclusion*.

Il permet à un seul thread à la fois d'accéder à une section critique protégée par ce mutex.

Exemple :

```c
pthread_mutex_lock(&mutex);

/* Section critique */

pthread_mutex_unlock(&mutex);
```

- `pthread_mutex_lock()` : verrouille le mutex.
- `pthread_mutex_unlock()` : libère le mutex.

Si un thread possède déjà le verrou, un autre thread qui appelle `pthread_mutex_lock()` doit attendre.

**Attention :** un mutex ne protège pas automatiquement une variable. Tous les accès concurrents à cette variable doivent respecter la même protection.

## 4. Déclarer un thread

On utilise le type `pthread_t`.

```c
pthread_t thread;
```

Cette variable permet de conserver l'identifiant du thread.

Pour plusieurs threads, on peut utiliser un tableau :

```c
pthread_t threads[3];
```

## 5. Créer un thread : pthread_create()

La fonction `pthread_create()` crée et lance un nouveau thread.

```c
pthread_create(&thread, NULL, routine, NULL);
```

Ses quatre arguments :

| Argument | Signification |
|---|---|
| `&thread` | Adresse où stocker l'identifiant du thread |
| `NULL` | Attributs par défaut |
| `routine` | Fonction exécutée par le thread |
| `NULL` | Argument transmis à la fonction |

La fonction exécutée doit respecter cette signature :

```c
void *routine(void *arg)
{
    return (NULL);
}
```

## 6. Attendre un thread : pthread_join()

```c
pthread_join(thread, NULL);
```

Cette fonction attend la terminaison du thread ciblé s'il travaille encore.

Elle permet également de récupérer son état de terminaison et de libérer les ressources associées à un thread joignable.

En pratique, pour chaque thread joignable créé, on prévoit généralement un `pthread_join()`.

Un thread détaché avec `pthread_detach()` constitue une exception.

## 7. Parallélisme et placement des boucles

### Deux boucles séparées

```c
for (int i = 0; i < 3; i++)
    pthread_create(&threads[i], NULL, routine, NULL);

for (int i = 0; i < 3; i++)
    pthread_join(threads[i], NULL);
```

On crée d'abord les trois threads, puis on les rejoint.

Ils peuvent donc travailler en même temps.

### Création et attente dans la même boucle

```c
for (int i = 0; i < 3; i++)
{
    pthread_create(&threads[i], NULL, routine, NULL);
    pthread_join(threads[i], NULL);
}
```

Ici, on attend chaque thread avant de créer le suivant.

On perd donc le parallélisme entre ces threads.

**À retenir :** l'ordre des appels à `pthread_join()` ne détermine pas l'ordre d'exécution des threads.

Un thread B peut terminer avant A même si on appelle `pthread_join()` sur A en premier.

## 8. Transmission d'arguments avec void *

Le quatrième argument de `pthread_create()` est un `void *`.

C'est un pointeur générique qui permet de transmettre l'adresse de différentes données :
- un entier ;
- une structure ;
- une chaîne de caractères ;
- etc.

Exemple :

```c
int ids[3] = {1, 2, 3};

pthread_create(&threads[0], NULL, routine, &ids[0]);
```

On transmet `&ids[0]`, c'est-à-dire l'adresse du premier élément, et non sa valeur.

Dans la fonction :

```c
void *routine(void *arg)
{
    int id = *(int *)arg;
    return (NULL);
}
```

Décomposition :
- `(int *)arg` : interprète le pointeur comme un pointeur vers un entier.
- `*(int *)arg` : récupère la valeur de cet entier.

**Attention :** la donnée transmise doit rester valide pendant son utilisation par le thread. Il faut aussi éviter de transmettre à plusieurs threads l'adresse d'une même variable de boucle qui change à chaque itération.

## 9. Compilation

Pour compiler un programme utilisant pthread :

```bash
gcc -Wall -Wextra -Werror -pthread main.c -o program
```

L'option `-pthread` permet de compiler et de lier le programme avec le support des threads POSIX.

---

## Les 5 idées à mémoriser absolument

1. Plusieurs threads peuvent accéder à la même mémoire.
2. Un accès concurrent non protégé peut provoquer une race condition.
3. Un mutex protège une section critique.
4. `pthread_create()` lance un thread ; `pthread_join()` attend sa terminaison.
5. `void *` permet de transmettre l'adresse d'une donnée à une fonction de thread.

---

## Ce que je dois encore apprendre

- `pthread_mutex_init()` et `pthread_mutex_destroy()`
- `pthread_cond_wait()` et `pthread_cond_signal()`
- Les variables de condition et les attentes synchronisées
- Les deadlocks et leur prévention
- Les files d'attente FIFO et EDF
- La gestion du burnout et du monitor thread
