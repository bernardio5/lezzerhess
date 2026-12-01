#include <stdio.h>
#include <stdlib.h>

#include "seqDescs.h"
#include "seqOrca.h"


void seqDescs::init() { 
  char typeLine[200], type, name[200], args[200]; 
  int indx; 

  FILE *inf = fopen("data/inDesc.txt", "r");
  if (!inf) { printf("nope\n"); }

  for (int i=0; i<36; ++i) { 
    if (!fgets(typeLine, 200, inf)) { printf("nope2"); }
    type = typeLine[0];
    indx = seqOrca::CtoI(type);  
    if (!fgets(name, 200, inf)) { printf("nope2"); }
    if (!fgets(args, 200, inf)) { printf("nope2"); }
    sprintf(blurbs[indx], "%s%s", name, args); 
    //printf("%d:: %s", indx, blurbs[indx]);
  }
  fclose(inf);   
}


void seqDescs::getBlurb(char which, char *buf) {
  int idx = seqOrca::CtoI(which); 
  sprintf(buf, "%s", blurbs[idx]);
}
