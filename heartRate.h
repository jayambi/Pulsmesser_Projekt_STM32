/*
 * heartRate.h
 *
 *  Created on: Apr 28, 2020
 *      Author: catreggionpo
 */

#ifndef INC_HEARTRATE_H_
#define INC_HEARTRATE_H_


/********************************************************************************************/
/* Includes                                                                                 */
/********************************************************************************************/
#include "main.h"


/********************************************************************************************/
/* Defines                                                                                  */
/********************************************************************************************/

// Filter Size for the second derivation
#define MEAN_FILTER_SIZE        15

// Pulse detection parameters
#define PULSE_MIN_THRESHOLD         300.0   // Minimal threshold for the pulse
#define PULSE_MAX_THRESHOLD         4000.0  // Maximal threshold

// Sice of the moving averaging filter
#define PULSE_BPM_SAMPLE_SIZE       15 //Moving average size

/********************************************************************************************/
/* Data Structures & Enumerations                                                                                */
/********************************************************************************************/

// Structure for the second derivation filter
struct meanDiffFilter_t
{
  float values[MEAN_FILTER_SIZE];
  uint8_t index;
  float sum;
  uint8_t count;
};

// Structure for the low pass filter
struct butterworthFilter_t
{
  float v[2];
  float result;
};

// Enumeration for the state machine
typedef enum PulseStateMachine {
    PULSE_IDLE,
    PULSE_TRACE_UP,
    PULSE_TRACE_DOWN
} PulseStateMachine;

/********************************************************************************************/
/* Functions                                                                                */
/********************************************************************************************/

float dcRemoval(uint32_t x,float *w, float alpha);
float meanDiff(float M,struct meanDiffFilter_t *filterValues);
void lowPassButterworthFilter( float x,struct butterworthFilter_t * filterResult );
void detectPulse(float sensor_value);


/********************************************************************************************/
/* Global variables                                                                               */
/********************************************************************************************/

extern uint32_t milsCounter; // Counter for the milliseconds
extern float currentBPM; // Current heart rate

#endif /* INC_I2C_H_ */
