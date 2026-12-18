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

static Graph* graph = NULL;

void ciao(void);
void dessine(void);
void keyboard_controls(int keycode);


/*  boucle infinie.*/
int main(int argc, char ** argv) {
  /* tentative de création d'une fenêtre pour GL4Dummies */
  if (argc != 2){
    exit(1);
  }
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
  graph = create_graph(20, gl4dpGetWidth() / 2, gl4dpGetHeight() / 2, _rgb(255, 255, 255), _rgb(255, 255, 255));
  if (graph == NULL){
    exit(1);
  }
  gl4dpClearScreenWith(_rgb(255, 255, 255));
  atexit(ciao);
  gl4duwKeyDownFunc(keyboard_controls);
  gl4duwDisplayFunc(dessine);
  gl4duwMainLoop();
  return 0;
}

void ciao(void) {
  free_graph(&graph);
  gl4duClean(GL4DU_ALL);
}

void dessine(void){
  draw_graph(graph);
  gl4dpUpdateScreen(NULL);
}

void keyboard_controls(int keycode){
  if (graph == NULL){
    exit(1);
  }

  switch(keycode){

    case GL4DK_z:
      // Zoom out
      change_graph_scale(graph, graph->scale + (graph->scale / 3));
      break;

    case GL4DK_a:
      // Zoom in
      change_graph_scale(graph, graph->scale - (graph->scale / 3));
      break;

    case GL4DK_UP:
      // Move up
      change_graph_origin(graph, graph->origin_x, graph->origin_y - graph->scale);
      break;

    case GL4DK_DOWN:
      // Move down
      change_graph_origin(graph, graph->origin_x, graph->origin_y + graph->scale);
      break;

    case GL4DK_LEFT:
      // Move left
      change_graph_origin(graph, graph->origin_x + graph->scale, graph->origin_y);
      break;

    case GL4DK_RIGHT:
      // Move right
      change_graph_origin(graph, graph->origin_x - graph->scale, graph->origin_y);
      break;

    default:
      break;

  }
}

