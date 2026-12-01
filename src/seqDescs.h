#pragma once

#include <cstring>
#include <stdlib.h>

#include "seqOrca.h"

class seqDescs {
/* 35 instruments, help blurb for each one
  putting that much blurb in code sux; put it in a text file and load it
  but only load it once & only have one set of blurbs: this thing


*/

public:
    seqDescs() {}
    ~seqDescs() {}
    void init();
    void getBlurb(char whichInst, char *buf);
    char blurbs[36][500]; 
};
