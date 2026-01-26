# Problème des mariages stables
Algorithme de Gale–Shapley.

Repo Github : [https://github.com/myumally/Pb_des_mariages_stable_-Gale_Shapley-](https://github.com/myumally/Pb_des_mariages_stable_-Gale_Shapley-/tree/main)\
Par Domitille VALE, rapport par Louis-Max HARTER


Le but est de faire un algorithme, qui, en fonction de deux groupes de personnes A et B et de leurs préférences, formera des paires stables.\
On considère que toutes les paires sont stables s'il n'existe pas deux paires préfèrent se séparer pour former une autre paire.

Par exemple, pour deux paires (A1, B1), (A2, B2), il ne faudrait pas A1 préfère se mettre avec B2 plutôt que B1, et que B2 préfère se mettre avec A1 plutôt que A2.

# Méthode de travail

Domitile a utilisé Git pour son projet, et a choisi de représenter le groupe A avec des identifiants entier (1, 2, …) et le groupe B avec des identifiants en chaîne de caractères ("A", "B", "C").\
Cette méthode permet d'éviter de confondre les deux, un élément du groupe A devant se mettre forcément avec un élément du groupe B.

Toutefois, cela vient créer une dissymétrie entre les deux groupes, alors qu'ils jouent un rôle analogue et que l'on aimerait pouvoir les intervertir.\
Pour y arriver, Domitile a donc fait le choix judicieux d'utiliser des templates, ce qui permet d'appliquer sa solution à toute liste d'éléments qui implémentent (au moins) une fonction de comparaison.

On notera $n$ le nombre de participants par catégorie $n = |A| = |B|$

# Description de l'algorithme

L'algorithme procède en plusieurs itérations de deux temps chacune, voici un pseudo-code:
- Tant que tous les candidats de A ne sont pas attribués (`SoloA` non vide)
    - On prend un candidat `c` de A (`SoloA`) n'ayant pas encore été attribué.
    - Ce candidat fait une proposition à son décideur préféré de B ne l'ayant pas encore refusé.
        - Si la proposition est refusée on remet `c` dans `SoloA`
        - Sinon, on met le candidat précédent du décideur dans `SoloA`, et on inscrit `c` à la place.

Une proposition est refusée, si le décideur préfère le candidat actuel au candidat `c`.

# Terminaison
À chaque itération, la somme de la liste des indices de `Wanted` est strictement croissante (variant de boucle).\
Chaque indice de la liste `Wanted` étant majoré par le nombre de refus qu'un candidat peut obtenir, il ne nous reste plus qu'à prouver qu'un candidat ne peut pas se faire refuser plus de $n-1$ fois.

Supposons qu'un candidat $c$ se fasse refuser $n$ fois. Cela veut dire que chaque personne du groupe $B$ a un meilleur candidat que $c$, et donc, qu'il existe $n$ autres candidats dans $A$, dont $|A| = 1 + n$, ce qui est impossible.

Le nombre de refus étant majoré par $n-1$, le nombre de candidats étant $n$, nous en déduisons que le corps de boucle s'exécutera en au plus $n(n-1) = O(n^2)$ itérations.


# Correction

Nous avons comme invariant de boucle, le fait que chaque personne du groupe $A$ a comme prochaine proposition le décideur préféré qui ne l'a pas encore refusé.\
Et pour le groupe des décideurs, qu'ils ont le meilleur candidat ayant candidaté chez eux.

Cet invariant est vrai avant le corps de boucle, et est préservé à chaque itération car les candidats candidatent par ordre décroissant de préférence, et que les décideurs refusent à chaque fois le candidat qu'ils préfèrent le moins.

Supposons (A1, B1), (A2, B2), tels que A1 préfère se mettre avec B2, et que B2 préfère se mettre avec A1.\
Alors, A1 aurait candidaté auprès de B2 avant de candidater auprès de B1 (invariant de boucle), et B2 aurait alors refusé A2 car il préfère A1 (invariant de boucle).

Un tel couple d'association ne pouvant exister, on en déduit que tous les mariages sont stables.

# Complexité

La complexité en temps est en $O(n^2)$, cf terminaison. La complexité en mémoire est aussi en $O(n^2)$, car nous avons besoin que chaque candidat ait ses priorités pour les n-1 autres candidats.

# Tests unitaires

J'ai mis en place des tests unitaires pour la solution proposée. Notamment en testant les cas :

- n=1 pour A et B
- A et B puis B et A
- Certains cas impossibles sont marqués ne peuvent pas être résolus, mais ne sont pas vérifiés notamment :
    - |A| < |B|
    - |A| > |B|

# Appréciation finale

J'ai apprécié le code conçis et la généricité qui a été utilisée. Des variables avec des noms un peu plus clair (`a`, `b`, `a0`) auraient pu être utilisées.\
le code ne sort pas le candidat de la pile si il n'est pas choisit par le décideur, ce qui laisse un code sans `else` après le `if` du décideur. Des commentaires auraient été appréciés pour décrire ce qu'il se passe, notamment pour ce cas. De même pour la présence d'un README.

L'IA à été utilisé pour rajouter des vérifications à celles déjà créées.