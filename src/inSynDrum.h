#pragma once
#include "stk/Instrmnt.h"
#include "stk/ADSR.h"
#include "stk/BlitSquare.h"
#include "stk/OnePole.h"
#include "stk/BiQuad.h"
#include "stk/Noise.h"

namespace stk {

/***************************************************/
/*! \class inSynDrum
    \brief wavetable/noise percussion

    Combines noise and ringing, with different ADSR's
    Envelopes are hardcoded for sustain/release to be ~0: noteoff's irrelevant. 
    

  
    Control Change Numbers: 
      Noise ADSR: A=0, D=1, SR===0.02    
      Ringtone ADSR: A=2, D=3, SR===0.02
      ringtone is square. 
      crossfade = 4 


    Two generators, one noise & one tone
    Each has its own triangular envelope, specified by
      max val, time to max, time to get back to 0
      these are linear? why not. 
    Note-off messages are ignored?



  don't need sustain/release, 


    by Perry R. Cook and Gary P. Scavone, 1995--2023.
*/
/***************************************************/

class inSynDrum : public Instrmnt
{
 public:
  //! Class constructor.
  /*!
    An StkError will be thrown if the rawwave path is incorrectly set.
  */
  inSynDrum( void );

  //! Class destructor.
  ~inSynDrum( void );

  //! Set instrument parameters for a particular frequency.
  void setFrequency( StkFloat frequency );

  //! Start envelope toward "on" target.
  void keyOn( void );

  //! Start envelope toward "off" target.
  void keyOff( void );

  //! Start a note with the given frequency and amplitude.
  void noteOn( StkFloat frequency, StkFloat amplitude );

  //! Stop a note with the given amplitude (speed of decay).
  void noteOff( StkFloat amplitude );

  //! Perform the control change specified by \e number and \e value (0.0 - 128.0).
  void controlChange( int number, StkFloat value );

  //! Compute and return one output sample.
  StkFloat tick( unsigned int channel = 0 );

  //! Fill a channel of the StkFrames object with computed outputs.
  /*!
    The \c channel argument must be less than the number of
    channels in the StkFrames argument (the first channel is specified
    by 0).  However, range checking is only performed if _STK_DEBUG_
    is defined during compilation, in which case an out-of-range value
    will trigger an StkError exception.
  */
  StkFrames& tick( StkFrames& frames, unsigned int channel = 0 );

 protected:
  ADSR      adsr1_, adsr2_; 
  BlitSquare *sq_; 
  Noise     noise_;

  OnePole   filter_;
  BiQuad    biquad_;
  StkFloat  crossfade_, loopGain_, lastFreq_;

};

inline StkFloat inSynDrum :: tick( unsigned int )
{

  lastFrame_[0] = (1.0-crossfade_) * adsr1_.tick() * noise_.tick(); 
  lastFrame_[0] += crossfade_ * adsr2_.tick() * sq_->tick(); 
  //biquad_.tick( lastFrame_[0] );
  //lastFrame_[0] += (1.0 - loopGain_) * biquad_.lastOut();
  lastFrame_[0] = filter_.tick( lastFrame_[0] );
  return lastFrame_[0];
}

inline StkFrames& inSynDrum :: tick( StkFrames& frames, unsigned int channel )
{
  unsigned int nChannels = lastFrame_.channels();

  StkFloat *samples = &frames[channel];
  unsigned int j, hop = frames.channels() - nChannels;
  if ( nChannels == 1 ) {
    for ( unsigned int i=0; i<frames.frames(); i++, samples += hop )
      *samples++ = tick();
  }
  else {
    for ( unsigned int i=0; i<frames.frames(); i++, samples += hop ) {
      *samples++ = tick();
      for ( j=1; j<nChannels; j++ )
        *samples++ = lastFrame_[j];
    }
  }

  return frames;
}

} // stk namespace

