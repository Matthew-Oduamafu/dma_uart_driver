//
// Created by Matthew Oduamafu on 08/11/2025.
//
/*
 * uart_dma_driver.h
 * UART driver with DMA for data logging
 */

#ifndef UART_DMA_DRIVER_H
#define UART_DMA_DRIVER_H

#include "stm32f0xx_hal.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>

// Buffer configuration
#define UART_TX_BUFFER_SIZE   512
#define UART_RX_BUFFER_SIZE   128

// UART Handle structure
typedef struct {
    UART_HandleTypeDef *huart;
    DMA_HandleTypeDef *hdma_tx;
    DMA_HandleTypeDef *hdma_rx;
    uint8_t tx_buffer[UART_TX_BUFFER_SIZE];
    uint8_t rx_buffer[UART_RX_BUFFER_SIZE];
    uint16_t tx_head;
    uint16_t tx_tail;
    bool tx_busy;
} UART_DMA_Handle;

// Function prototypes
HAL_StatusTypeDef UART_DMA_Init(UART_DMA_Handle *huart_dma, UART_HandleTypeDef *huart,
                                 DMA_HandleTypeDef *hdma_tx, DMA_HandleTypeDef *hdma_rx);
HAL_StatusTypeDef UART_DMA_Transmit(UART_DMA_Handle *huart_dma, const uint8_t *data, uint16_t length);
HAL_StatusTypeDef UART_DMA_TransmitString(UART_DMA_Handle *huart_dma, const char *str);
HAL_StatusTypeDef UART_DMA_Printf(UART_DMA_Handle *huart_dma, const char *format, ...);
void UART_DMA_TxCompleteCallback(UART_DMA_Handle *huart_dma);
bool UART_DMA_IsTxBusy(UART_DMA_Handle *huart_dma);

// Logging functions
void UART_LogInfo(UART_DMA_Handle *huart_dma, const char *message);
void UART_LogWarning(UART_DMA_Handle *huart_dma, const char *message);
void UART_LogError(UART_DMA_Handle *huart_dma, const char *message);
void UART_LogData(UART_DMA_Handle *huart_dma, const char *tag, float value);

#endif //UART_DMA_DRIVER_H