/*
heartRate.c

This library contains all functions to shape the IR value from the particle sensor and calculate the
heart rate.
This library functions are inspired by Raivis

Please look at the flowing link for more information:
https://morf.lv/implementing-pulse-oximeter-using-max30100

Autor: Gion-Pol Catregn (HTW Chur)
Version: 1.0
Changes:
16.04.20 First Version.
*/

/********************************************************************************************/
/* Includes                                                                                 */
/********************************************************************************************/

#include "heartRate.h"
#include "main.h"

/********************************************************************************************/
/* Local Variables                                                                          */
/********************************************************************************************/

float currentBPM; // Current heart rate


// Variables for the rolling average of the heart rate
static float valuesBPM[PULSE_BPM_SAMPLE_SIZE];
static float valuesBPMSum;
static uint8_t valuesBPMCount;
static uint8_t bpmIndex;

// Variable for the state
static uint8_t currentPulseDetectorState = PULSE_IDLE;

/********************************************************************************************/
 /* Functions                                                                               */
/********************************************************************************************/

// This Function removes the dc value from the signal
// Parameters: the actual value, intermediate value to store the actual value, response constant of the filter
// Return: value without dc part

float dcRemoval(uint32_t x,float *w, float alpha)
{
  float w_n = (float)x + alpha * *w ; 	// Formula to calculate the new value
  float y = w_n - *w;					// output of the filter
  *w = w_n; 							// store the value for the next calcualtion
  return y; 							// return the output of the value
}

// This Function makes the second derivation of the signal
// Parameters: the actual value, structure for the filter parameters
// Return: value after the second derivation

float meanDiff(float M,struct meanDiffFilter_t *filterValues)
{
  float avg = 0; // Reset the average

  // Sum up the stored values
  filterValues->sum -= filterValues->values[filterValues->index];
  filterValues->values[filterValues->index] = M;
  filterValues->sum += filterValues->values[filterValues->index];

  // Increment the index untill the filter is full
  filterValues->index++;
  filterValues->index = filterValues->index % MEAN_FILTER_SIZE;

  // Increment the count
  if(filterValues->count < MEAN_FILTER_SIZE)
    filterValues->count++;

  // Calculate the average of the signal
  avg = filterValues->sum / filterValues->count;
  // Return the value after the second derivation
  return (avg - M)-avg;
}

// This Function low passes the value
// Parameters: the actual value, structure for the filter parameters
// Return: value after the low pass filtering
void lowPassButterworthFilter( float x,struct butterworthFilter_t * filterResult )
{

  // Shift the filtered values
  filterResult->v[0] = filterResult->v[1];

  //Calculate the filter output
  filterResult->v[1] = (2.452372752527856026e-1 * x) + (0.50952544949442879485 * filterResult->v[0]);

  // Output the low pass filtered value
  filterResult->result = filterResult->v[0] + filterResult->v[1];
}


// This Function detects the pulse and calculates the heart rate. A roling average is performed.
// Parameters: the actual value
// Return: None, the heart rate is stored into a global variable

void detectPulse(float sensor_value)
{
  static float prev_sensor_value = 0;	// Previous sensor value
  static uint8_t values_went_down = 0;	// Direction of the values
  static uint32_t currentBeat = 0;		// Current beat
  static uint32_t lastBeat = 0;			// Last beat

  if(sensor_value > PULSE_MAX_THRESHOLD) // The finger is not on the sensor
  {
    currentPulseDetectorState = PULSE_IDLE; // Set the state to IDLE
    // Reset all variables
    prev_sensor_value = 0;
    lastBeat = 0;
    currentBeat = 0;
    values_went_down = 0;
  }

  // Start of the finite state machine (FSM)
  switch(currentPulseDetectorState)
  {
    case PULSE_IDLE: // Idle state
      // Wait until the puls threshold is reached
      if(sensor_value >= PULSE_MIN_THRESHOLD) {
        currentPulseDetectorState = PULSE_TRACE_UP; // Change the state
        values_went_down = 0; // Reset the value
      }
      break;

    case PULSE_TRACE_UP: // Signal is going up
      // If the signal is rising
      if(sensor_value > prev_sensor_value)
      {
        currentBeat = milsCounter;	// Store the millisecond value
        //printf("%d\r\n",currentBeat);
      }
      else	// The peak is reached
      {
    	// Calculate the difference between the current beat and the last beat
    	uint32_t beatDuration = currentBeat - lastBeat;
    	// store the last beat
    	lastBeat = currentBeat;
    	// Calculate the raw heart rate
        float rawBPM = 0;
        if(beatDuration > 0)
          rawBPM = 60000.0 / (float)beatDuration;
        // Output the heart rate to the serial output
        //printf("%f\r\n",rawBPM);

        // Roling average of the heart rate
        valuesBPM[bpmIndex] = rawBPM; // Store the actual rate
        valuesBPMSum = 0;	// Reset the sum
        for(int i=0; i<PULSE_BPM_SAMPLE_SIZE; i++)
        {
          valuesBPMSum += valuesBPM[i]; // Summ up all values
        }

        // Stor ethe amount of values
        bpmIndex++;
        bpmIndex = bpmIndex % PULSE_BPM_SAMPLE_SIZE;
        // Increment the count
        if(valuesBPMCount < PULSE_BPM_SAMPLE_SIZE)
          valuesBPMCount++;

        // Calculate the filteret heart rate
        currentBPM = valuesBPMSum / valuesBPMCount;

        // Change the state / The signal is going down
        currentPulseDetectorState = PULSE_TRACE_DOWN;

      }
      break;

    case PULSE_TRACE_DOWN: // Signal is going down.
      if(sensor_value < prev_sensor_value) // The signal is still going down
      {
        values_went_down++; // increment the values
      }

      if(sensor_value < PULSE_MIN_THRESHOLD) // The signal reaches the threshold
      {
        currentPulseDetectorState = PULSE_IDLE; // Change the state to idle
      }
      break;
  } // End of the finite state machine (FSM)
  // Store the sensor value
  prev_sensor_value = sensor_value;
 // printf("%f\r\n",prev_sensor_value);
}


