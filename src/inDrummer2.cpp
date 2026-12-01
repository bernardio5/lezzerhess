/***************************************************/
/*! \class inDrummer2
    \brief STK drum sample player class.

    This class implements a drum sampling
    synthesizer using FileWvIn objects and one-pole
    filters.  The drum rawwave files are sampled
    at 22050 Hz, but will be appropriately
    interpolated for other sample rates.  You can
    specify the maximum polyphony (maximum number
    of simultaneous voices) via a #define in the
    Drummer.h.

    by Perry R. Cook and Gary P. Scavone, 1995--2023.
*/
/***************************************************/

#include "inDrummer2.h"
#include <cmath>
#include <string>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

#include "seqOrca.h"

namespace stk {

				  

inDrummer2 :: inDrummer2( char instSet ) : Instrmnt()
{
  // This counts the number of sounding voices.
  nSounding_ = 0;
  soundOrder_ = std::vector<int> (DRUM_POLYPHONY, -1);
  soundNumber_ = std::vector<int> (DRUM_POLYPHONY, -1);

  std::string path = "/home/neal/nomad/consoled/mine/data"; 

  for (int i=0; i<35; ++i) {
    waveNames[i] = "x";
  }
  int place;
  std::string fn;
  fs::path pt; 
  for (const auto & entry : fs::directory_iterator(path)) {
    pt = entry.path();
    fn = pt.filename();
    if ((fn[0]==instSet)&&(fn[2]=='_')) {
      place = seqOrca::CtoI(fn[1]);
      waveNames[place] = fn;
    }
  }
  helpStr = " ";
  for (int i=0; i<35; ++i) { 
      helpStr = helpStr + waveNames[i] + "\n";
      ++soundsLoaded;
  
  }
  // if soundsLoaded==0, you have trouble
}

inDrummer2 :: ~inDrummer2( void ) { }

void inDrummer2 :: noteOn( StkFloat instrument, StkFloat amplitude )
{
  int noteNumber = (int)(floor(instrument));
    
  // If we already have a wave of this note number loaded, just reset
  // it.  Otherwise, look first for an unused wave or preempt the
  // oldest if already at maximum polyphony.
  int iWave;
  for ( iWave=0; iWave<DRUM_POLYPHONY; iWave++ ) {
    if ( soundNumber_[iWave] == noteNumber ) {
      if ( waves_[iWave].isFinished() ) {
        soundOrder_[iWave] = nSounding_;
        nSounding_++;
      }
      waves_[iWave].reset();
      filters_[iWave].setPole( 0.999 - (amplitude * 0.6) );
      filters_[iWave].setGain( amplitude );
      break;
    }
  }

  if ( iWave == DRUM_POLYPHONY ) { // This note number is not currently loaded.
    if ( nSounding_ < DRUM_POLYPHONY ) {
      for ( iWave=0; iWave<DRUM_POLYPHONY; iWave++ )
        if ( soundOrder_[iWave] < 0 ) break;
      nSounding_ += 1;
    }
    else { // interrupt oldest voice
      for ( iWave=0; iWave<DRUM_POLYPHONY; iWave++ )
        if ( soundOrder_[iWave] == 0 ) break;
      // Re-order the list.
      for ( int j=0; j<DRUM_POLYPHONY; j++ ) {
        if ( soundOrder_[j] > soundOrder_[iWave] )
          soundOrder_[j] -= 1;
      }
    }
    soundOrder_[iWave] = nSounding_ - 1;
    soundNumber_[iWave] = noteNumber;

    // Concatenate the STK rawwave path to the rawwave file
   waves_[iWave].openFile( (Stk::rawwavePath() + waveNames[ noteNumber ]).c_str());

    if ( Stk::sampleRate() != 22050.0 )
      waves_[iWave].setRate( 22050.0 / Stk::sampleRate() );
    filters_[iWave].setPole( 0.999 - (amplitude * 0.6) );
    filters_[iWave].setGain( amplitude );
  }

}

void inDrummer2 :: noteOff( StkFloat amplitude )
{
  // Set all sounding wave filter gains low.
  int i = 0;
  while ( i < nSounding_ ) filters_[i++].setGain( amplitude * 0.01 );
}

} // stk namespace
