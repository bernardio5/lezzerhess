

#include "inSynDrum.h"
namespace stk {


inSynDrum :: inSynDrum( void ) {
  sq_ = new BlitSquare(); 

  adsr1_.setAllTimes(0.027778, 0.11111, 0.001, 0.01);  // 24xx xxxx
  adsr2_.setAllTimes(0.111111, 0.22222, 0.001, 0.01);  // xx4e xxxx
  filter_.setPole(0.5);                                // xxxx ixxx
  loopGain_ = 0.5;                                     // xxxx xixx
  lastFreq_ = 440.0; 
  sq_->setFrequency(lastFreq_);
  biquad_.setResonance(lastFreq_, 0.98, true);         // xxxx xxyx
                                                       //=244eiiy8
  crossfade_ = 0.3;
}
   

inSynDrum :: ~inSynDrum( void ) { 
  delete sq_;
}


void inSynDrum :: keyOn( void ) { adsr1_.keyOn(); adsr2_.keyOn(); }
void inSynDrum :: keyOff( void ) { adsr1_.keyOff(); adsr2_.keyOff(); }

void inSynDrum :: setFrequency(StkFloat frequency) {
  lastFreq_ = frequency; 
  sq_->setFrequency(frequency);
  biquad_.setResonance(frequency, 0.98, true);
}


void inSynDrum :: noteOn( StkFloat frequency, StkFloat amplitude ) {
  this->keyOff(); //?? why needed??
  filter_.setGain(amplitude); 
  this->setFrequency(frequency); 
  this->keyOn();
}

void inSynDrum :: noteOff( StkFloat amplitude ) { this->keyOff(); }


void inSynDrum :: controlChange( int number, StkFloat value ) {
  // avoid 0!
  switch (number) {
    case 0: adsr1_.setAttackTime( value + 0.01 ); break; 
    case 1: adsr1_.setDecayTime( (3.0 * value) + 0.01 ); break; 
    case 2: adsr2_.setAttackTime( value ); break; 
    case 3: adsr2_.setDecayTime( (3.0 * value) + 0.01 ); break; 
    case 4: filter_.setPole( value );break; 
    case 5: loopGain_ = value; break; 
    case 6: biquad_.setResonance(lastFreq_, value, true); break; 
    default: break; 
  }
}




} // stk namespace
