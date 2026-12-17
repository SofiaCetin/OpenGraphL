/*!\file window.c
 * \brief embryon d'un outil de dessin de type paint.
 * \author Farès BELHADJ, amsi@up8.edu
 * \date September 23 2024
 */

#include "tiny4D.h"
#include "toolbar.h"
#include "graph.h"

#define HEIGHT 400
#define WIDTH 400

void ciao(void);
void dessine(void);


/*  boucle infinie.*/
int main(int argc, char ** argv) {
  /* tentative de création d'une fenêtre pour GL4Dummies */
  if(!gl4duwCreateWindow(argc, argv, /* args du programme */
			 "OpenGraphL", /* titre */
			 0, 0, WIDTH, HEIGHT, /* x,y, largeur, heuteur */
			 GL4DW_SHOWN) /* état visible */) {
    /* ici si échec de la création souvent lié à un problème d'absence
     * de contexte graphique ou d'impossibilité d'ouverture d'un
     * contexte OpenGL (au moins 3.2) */
    return 1;/* code d'erreur - echec d'ouverture de fenêtre */
  }
  gl4dpInitScreen();
  gl4dpClearScreenWith(_rgba(255, 255, 255, 0));
  atexit(ciao);
  gl4duwDisplayFunc(dessine);
  gl4duwMainLoop();
  return 0;
}

/*!\brief appelée au moment de sortir du programme (atexit), elle
 *  libère les éléments utilisés par GL4Dummies.*/
void ciao(void) {
  gl4duClean(GL4DU_ALL);
}

/*!\brief fonction appelée à chaque display par la gl4duwMainLoop.*/
void dessine(void){
  Graph* graph = create_graph(100, WIDTH / 2, HEIGHT / 2, _rgba(255, 255, 255, 255), _rgba(255, 255, 255, 255));
  draw_graph(graph, WIDTH, HEIGHT);
  gl4dpUpdateScreen(NULL);
}
