#include <libopencm3/stm32/i2c.h>

#include "utils.h"
#include "hardware.h"
#include "PINOUT_VARIANCE.h"
#include "data.h"

extern itc_command ppg;
extern struct ppgData_s ppgData;
extern uint8_t itcDataBuffer[255];
extern volatile uint32_t system_millis;

void readPPG(){
	ppg.address = PPG_READ_REG;
	ppg.value = 0;
	i2c_transfer7(PPG_ITC, PPG_ADDR, ppg.rawCmd, 1, itcDataBuffer, 6);

	ppgData.red = ((uint32_t)itcDataBuffer[0] << 16)  |
                  ((uint32_t)itcDataBuffer[1] << 8 )  |
                  (uint32_t) itcDataBuffer[2];
    ppgData.red &= 0x03FFFF;
    ppgData.ired = ((uint32_t)itcDataBuffer[3] << 16) |
                   ((uint32_t)itcDataBuffer[4] << 8 ) |
                   (uint32_t) itcDataBuffer[5];
    ppgData.ired &= 0x03FFFF;
}
/*
void processPPG(void) {
    static uint32_t lastBeatTimeMs = 0;
    static uint32_t previousIrValue = 0;
    static uint32_t localMaxIr = 0;
    static uint32_t localMinIr = 0x03FFFF;
    static uint8_t isSignalRising = 0;

    uint32_t currentIrValue;
    uint32_t detectionThreshold;
    uint32_t timeBetweenBeatsMs;

    currentIrValue = ppgData.ired;

    // 1. Detección de dedo: Si el valor de IR es muy bajo, no hay dedo.
    if (currentIrValue < 50000) {
        ppgData.processedHR = 0;
        lastBeatTimeMs = system_millis;

        localMaxIr = 0;
        localMinIr = 0x03FFFF;
        return; // Detenemos el cálculo aquí
    }

    // 2. Timeout: Si pasan más de 2.5 segundos sin detectar un latido, poner HR a 0
    if ((system_millis - lastBeatTimeMs) > 2500) {
        ppgData.processedHR = 0;
    }





    if (currentIrValue > localMaxIr) localMaxIr = currentIrValue;
    if (currentIrValue < localMinIr) localMinIr = currentIrValue;

    localMaxIr -= (localMaxIr - currentIrValue) >> 6;
    localMinIr += (currentIrValue - localMinIr) >> 6;

    detectionThreshold = localMinIr + ((localMaxIr - localMinIr) / 2);

    if (currentIrValue > previousIrValue) {
        isSignalRising = 1;
    } else if (currentIrValue < previousIrValue && isSignalRising == 1 && currentIrValue > detectionThreshold) {
        isSignalRising = 0;
        timeBetweenBeatsMs = system_millis - lastBeatTimeMs;

        if (timeBetweenBeatsMs > 300 && timeBetweenBeatsMs < 2000) {
            ppgData.processedHR = 60000 / timeBetweenBeatsMs;
        }
        lastBeatTimeMs = system_millis;
    }

    previousIrValue = currentIrValue;

}
*/

void processPPG(void) {
    static uint32_t lastBeatTimeMs = 0;
    static uint32_t previousIrValue = 0;
    static uint32_t localMaxIr = 0;
    static uint32_t localMinIr = 0x03FFFF;
    static uint8_t isSignalRising = 0;

    // Búfer para el filtro de media móvil
    static uint32_t ir_history[4] = {0};

    uint32_t rawIrValue;
    uint32_t currentIrValue;
    uint32_t detectionThreshold;
    uint32_t timeBetweenBeatsMs;

    rawIrValue = ppgData.ired;

    // 1. Detección de dedo
    if (rawIrValue < 50000) {
        ppgData.processedHR = 0;
        lastBeatTimeMs = system_millis;
        localMaxIr = 0;
        localMinIr = 0x03FFFF;
        // Limpiamos el historial para que no arrastre basura
        ir_history[0] = ir_history[1] = ir_history[2] = ir_history[3] = 0;
        return;
    }

    // 2. Timeout
    if ((system_millis - lastBeatTimeMs) > 2500) {
        ppgData.processedHR = 0;
    }

    // --- 3. FILTRO DE MEDIA MÓVIL ---
    // Si el historial está vacío (acabas de poner el dedo), lo llenamos de golpe
    if (ir_history[0] == 0) {
        ir_history[0] = ir_history[1] = ir_history[2] = ir_history[3] = rawIrValue;
    }

    // Recorremos los datos antiguos y metemos el nuevo
    ir_history[0] = ir_history[1];
    ir_history[1] = ir_history[2];
    ir_history[2] = ir_history[3];
    ir_history[3] = rawIrValue;

    // Sacamos el promedio (>> 2 es una forma súper rápida de dividir entre 4)
    currentIrValue = (ir_history[0] + ir_history[1] + ir_history[2] + ir_history[3]) >> 2;


    // --- 4. CÁLCULO DE PICOS (Ahora con la señal limpia) ---
    if (currentIrValue > localMaxIr) localMaxIr = currentIrValue;
    if (currentIrValue < localMinIr) localMinIr = currentIrValue;

    // ACELERÉ UN POCO EL DECAY (De >> 6 a >> 5) para que se adapte más rápido
    localMaxIr -= (localMaxIr - currentIrValue) >> 5;
    localMinIr += (currentIrValue - localMinIr) >> 5;

    detectionThreshold = localMinIr + ((localMaxIr - localMinIr) / 2);

    if (currentIrValue > previousIrValue) {
        isSignalRising = 1;
    } else if (currentIrValue < previousIrValue && isSignalRising == 1 && currentIrValue > detectionThreshold) {
        isSignalRising = 0;
        timeBetweenBeatsMs = system_millis - lastBeatTimeMs;

        // Rango de latidos válidos (30 BPM a 200 BPM)
        if (timeBetweenBeatsMs > 300 && timeBetweenBeatsMs < 2000) {
            ppgData.processedHR = 60000 / timeBetweenBeatsMs;
        }
        lastBeatTimeMs = system_millis;
    }

    previousIrValue = currentIrValue;
}
