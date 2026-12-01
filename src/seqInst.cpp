
#include "seqInst.h"
#include "seqDescs.h"

// my own!
#include "inDrummer2.h"
#include "inBandedWG2.h"
#include "inWaves.h"
#include "inSimple2.h"
#include "inSynDrum.h"

#include "../include/RtAudio.h"
#include <math.h>
#include <algorithm>
#include <cstdlib>


// direct children of instrument class
#include "../include/BlowBotl.h"
#include "../include/Bowed.h"
#include "../include/Flute.h"
#include "../include/Plucked.h"
#include "../include/Shakers.h"
//#include "../include/Simple.h"
#include "../include/Sitar.h"
#include "../include/StifKarp.h"
#include "../include/VoicForm.h"
#include "../include/Whistle.h"

// children of FM
#include "../include/BeeThree.h"
#include "../include/FMVoices.h"
#include "../include/Rhodey.h"
#include "../include/TubeBell.h"
#include "../include/Wurley.h"

#include "../include/SKINImsg.h"
using std::min;


seqInst::~seqInst() { // deallocate elements
	if (instP!=0) { delete instP; }
}


void seqInst::init(int rw, char type, seqTunerRow *t, inMixer *mx, seqDescs *d) { 
	myRow = rw; 
	myType = SEQ_INST_NULL;
	theTuner = t; 
	theMixer = mx; 
	instP = 0; 
	theDescs = d;
	editType(type); 
}


void seqInst::editType(char type) {
	if (type==myType) return; 
	Instrmnt *newp = 0; 
	StkFloat tonic = (StkFloat)theTuner->freq(0);
    inBandedWG2 *b;
    inDrummer2 *d; 
    char tempStr[1490];
	switch (type) { 
		case SEQ_IN_SAMP_A:		d = new inDrummer2('a'); strcpy(tempStr, d->helpStr.c_str()); newp=d; break;
		case SEQ_IN_SAMP_B:		d = new inDrummer2('b'); strcpy(tempStr, d->helpStr.c_str()); newp=d; break;
		case SEQ_IN_SAMP_C:		d = new inDrummer2('c'); strcpy(tempStr, d->helpStr.c_str()); newp=d; break;
		case SEQ_IN_SYNDRUM: 	newp = new inSynDrum(); break;
	    case SEQ_IN_SINE: 			 
	    case SEQ_IN_SQUARE: 
	    case SEQ_IN_SAW: 
	    case SEQ_IN_NOISE: 		newp = new inWaves(type); break;
		case SEQ_IN_BAR: 		b = new inBandedWG2(); b->setPreset(0); newp=b; break;
		case SEQ_IN_TUNEDBAR: 	b = new inBandedWG2(); b->setPreset(1); newp=b; break;
		case SEQ_IN_GLASSHARM: 	b = new inBandedWG2(); b->setPreset(2); newp=b; break;
		case SEQ_IN_BOWL: 		b = new inBandedWG2(); b->setPreset(3); newp=b; break;
		case SEQ_IN_B3:	 		newp = new BeeThree(); break;
		case SEQ_IN_FMVOICES:	newp = new FMVoices(); break;
		case SEQ_IN_RHODEY:	 	newp = new Rhodey(); break;
		case SEQ_IN_TUBEBELL:	newp = new TubeBell(); break;
		case SEQ_IN_WURLEY:	 	newp = new Wurley(); break;
/*		case SEQ_IN_BLOW: 		newp = new BlowBotl(); break;
		case SEQ_IN_BOWED: 		newp = new Bowed(); break;
		case SEQ_IN_FLUTE: 		newp = new Flute(tonic); break;
		case SEQ_IN_PLUCKED: 	newp = new Plucked(); break;
		case SEQ_IN_SHAKERS:	newp = new Shakers(); break;
		case SEQ_IN_SITAR:	 	newp = new Sitar(); break;
		case SEQ_IN_STIF:	 	newp = new StifKarp(); break;
		case SEQ_IN_VOICE:	 	newp = new VoicForm(); break;
		case SEQ_IN_WHISTLE:	newp = new Whistle(); break;
*/		default: 				newp = new inSimple2(); break; 
	} 
	if (newp!=0) { 		// mutex!
		myType = type; 
		if (instP!=0) { delete instP; }
		instP = newp; 
		theMixer->setInst(myRow, instP);
		char tmp[500];
		theDescs->getBlurb(type, tmp); 
		sprintf(infoStr, "%s\n%s", tmp, tempStr); 
	}
}


std::string seqInst::getDefaults() {
	std::string res = "12iixxxi"; 
	switch (myType) { 
		case SEQ_IN_SAMP_A: 
		case SEQ_IN_SAMP_B: 	
		case SEQ_IN_SAMP_C: 	res = "xxxxxxx5"; break;  // 'x'=>unused dont care
		case SEQ_IN_SYNDRUM: 	res = "24ii48f5"; break;  

	    case SEQ_IN_SINE: 			 
	    case SEQ_IN_SQUARE: 
	    case SEQ_IN_SAW: 
	    case SEQ_IN_NOISE: 		res = "22v2ixx7"; break;

		case SEQ_IN_BAR: 			
		case SEQ_IN_TUNEDBAR:		
		case SEQ_IN_GLASSHARM:		
		case SEQ_IN_BOWL:		res = "m00m00xg"; break; // all the same banded 

		case SEQ_IN_B3:	 			
		case SEQ_IN_RHODEY:	 		
		case SEQ_IN_TUBEBELL:	 	
		case SEQ_IN_WURLEY:	 	res = "zz2mgxxg"; 	break;
		case SEQ_IN_FMVOICES:	res = "z0mggxxg"; 	break;

		default:			 	res = "26rfmmxg"; break; // simple
	}
	return res; 
}


void seqInst::trigger(char evt, seqKeyable *ctrls) {
	switch (myType) { 
		case SEQ_IN_SAMP_A: 
		case SEQ_IN_SAMP_B: 	
		case SEQ_IN_SAMP_C: 	triggerAsSampDrum(evt, ctrls); break; 
		case SEQ_IN_SYNDRUM: 	triggerAsSynDrum(evt, ctrls); break; 

	    case SEQ_IN_SINE: 			 
	    case SEQ_IN_SQUARE: 
	    case SEQ_IN_SAW: 
	    case SEQ_IN_NOISE: 		triggerAsWaves(evt, ctrls); break;

		case SEQ_IN_BAR: 
		case SEQ_IN_TUNEDBAR:	
		case SEQ_IN_GLASSHARM:	
		case SEQ_IN_BOWL:		triggerAsBanded(evt, ctrls); break;

		case SEQ_IN_B3:	 			
		case SEQ_IN_FMVOICES:	 	
		case SEQ_IN_RHODEY:	 		
		case SEQ_IN_TUBEBELL:	 	
		case SEQ_IN_WURLEY:	 	triggerAsFM(evt, ctrls); break;

		default: 				triggerAsSimple(evt, ctrls); break; 
	}
}




///////////////////////////////////////////// simple (sine/square/saw/noise)
// wave generator + env + filter, loudness set by params[7], seq sets pitch, tuned


void seqInst::triggerAsSampDrum(char evt, seqKeyable *ctrls) {
	StkFloat amp = ctrls[7].val(); // should be range [0,1]
	if (evt=='.') { 
		instP->noteOff( amp );
	} else {
		float pitch = (StkFloat)(seqOrca::CtoI(evt)); 
        instP->noteOn( pitch, amp );
	}
}


void seqInst::triggerAsWaves(char evt, seqKeyable *ctrls) {
	instP->controlChange(0, ctrls[0].val()); // ADSR
	instP->controlChange(1, ctrls[1].val()); 
	instP->controlChange(2, ctrls[2].val());
	instP->controlChange(3, ctrls[3].val());
	instP->controlChange(4, (ctrls[4].val()*0.9)+0.05); // z-pole
	StkFloat amp = ctrls[7].val(); // volume
	if (evt=='.') { 
		instP->noteOff( amp );
	} else {
		int deg = seqOrca::CtoI(evt); // pitch control  
		StkFloat pitch = (StkFloat)theTuner->freq(deg);
        instP->noteOn( pitch, amp );
	}
}


// children of banded
void seqInst::triggerAsBanded(char evt, seqKeyable *ctrls) {
	instP->controlChange(2, 128.0 * ctrls[0].val()); // bow pressure
	instP->controlChange(4, 128.0 * ctrls[1].val() ); // bow motion
	instP->controlChange(11, 128.0 * ctrls[2].val()); // vibrato frequency
	instP->controlChange(1, 128.0 * ctrls[3].val()); // base gain 
	instP->controlChange(128, 128.0 * ctrls[4].val()); // bow velocity
	instP->controlChange(64, 128.0 * ctrls[5].val()); // set striking-- more or less than 0.5
	// 16: instrument presets 0 1 2 3
	StkFloat amp = ctrls[7].val(); // should be range [0,1]
	if (evt=='.') { 
		instP->noteOff( amp );
	} else {
		int deg = seqOrca::CtoI(evt); // pitch control  
		StkFloat pitch = (StkFloat)theTuner->freq(deg);
        instP->noteOn( pitch, amp );
	}
}



// children of FM 
void seqInst::triggerAsFM(char evt, seqKeyable *ctrls) {
	instP->controlChange(2,   128.0 * ctrls[0].val()); // feedback gain
	instP->controlChange(4,   128.0 * ctrls[1].val() ); // 'op3' gain
	instP->controlChange(11,  128.0 * ctrls[2].val()); // LFO speed (maps to [0,1536])
	instP->controlChange(1,   128.0 * ctrls[3].val()); // LFO "depth" (apmlitude?)
	instP->controlChange(128, 128.0 * ctrls[4].val()); // "ADSR 2&4 target" -- ?

	StkFloat amp = ctrls[7].val(); // should be range [0,1]
	if (evt=='.') { 
		instP->noteOff( amp );
	} else {
		int deg = seqOrca::CtoI(evt); // pitch control  
		StkFloat pitch = (StkFloat)theTuner->freq(deg);
        instP->noteOn( pitch, amp );
	}
}


// 
void seqInst::triggerAsSynDrum(char evt, seqKeyable *ctrls) {
	instP->controlChange(0, ctrls[0].val()); // noise ADSR A - secs
	instP->controlChange(1, ctrls[1].val()); //            D - secs 
	instP->controlChange(2, ctrls[2].val()); // noise max
	instP->controlChange(3, ctrls[3].val()); // noise filter z-pole 
	instP->controlChange(4, ctrls[4].val()); // ring ADSR  A - secs
	instP->controlChange(5, ctrls[5].val()); //            D - secs
	instP->controlChange(6, ctrls[6].val()); // ring max
	StkFloat amp = ctrls[7].val(); // should be range [0,1]
	if (evt=='.') { 
		instP->noteOff( amp );
	} else {
		int deg = seqOrca::CtoI(evt); // pitch control  
		StkFloat pitch = (StkFloat)theTuner->freq(deg);
        instP->noteOn( pitch, amp );
	}
}


void seqInst::triggerAsSimple(char evt, seqKeyable *ctrls) {
	instP->controlChange(0, ctrls[0].val()); // ADSR A - secs
	instP->controlChange(1, ctrls[1].val()); // ADSR D - secs * 0.1
	instP->controlChange(2, ctrls[2].val()); //      S - %
	instP->controlChange(3, ctrls[3].val()); //      R - secs * 3.0
	instP->controlChange(4, ctrls[4].val());  // filter z-pole 
	instP->controlChange(5, ctrls[5].val() ); // crossfade noise vs sine
	instP->controlChange(6, ctrls[6].val()); // base gain 
	StkFloat amp = ctrls[7].val(); // should be range [0,1]
	if (evt=='.') { 
		instP->noteOff( amp );
	} else {
		int deg = seqOrca::CtoI(evt); // pitch control  
		StkFloat pitch = (StkFloat)theTuner->freq(deg);
        instP->noteOn( pitch, amp );
	}
}

