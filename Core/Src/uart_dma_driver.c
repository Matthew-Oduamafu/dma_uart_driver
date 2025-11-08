//
// Created by Matthew Oduamafu on 08/11/2025.
//
/*
 * uart_dma_driver.c
 * Implementation of UART driver with DMA
 */


#include "uart_dma_driver.h"
#include <string.h>
#include <stdio.h>

// Initialize UART with DMA
HAL_StatusTypeDef UART_DMA_Init(UART_DMA_Handle *huart_dma, UART_HandleTypeDef *huart,
                                 DMA_HandleTypeDef *hdma_tx, DMA_HandleTypeDef *hdma_rx) {
    huart_dma->huart = huart;
    huart_dma->hdma_tx = hdma_tx;
    huart_dma->hdma_rx = hdma_rx;
    huart_dma->tx_head = 0;
    huart_dma->tx_tail = 0;
    huart_dma->tx_busy = false;

    memset(huart_dma->tx_buffer, 0, UART_TX_BUFFER_SIZE);
    memset(huart_dma->rx_buffer, 0, UART_RX_BUFFER_SIZE);

    return HAL_OK;
}

// Transmit data using DMA
HAL_StatusTypeDef UART_DMA_Transmit(UART_DMA_Handle *huart_dma, const uint8_t *data, uint16_t length) {
    if (length == 0) return HAL_OK;
    if (length > UART_TX_BUFFER_SIZE) return HAL_ERROR;

    // Wait if previous transmission is ongoing
    uint32_t timeout = HAL_GetTick() + 1000;
    while (huart_dma->tx_busy && HAL_GetTick() < timeout);

    if (huart_dma->tx_busy) return HAL_TIMEOUT;

    // Copy data to buffer
    memcpy(huart_dma->tx_buffer, data, length);
    huart_dma->tx_busy = true;

    // Start DMA transmission
    return HAL_UART_Transmit_DMA(huart_dma->huart, huart_dma->tx_buffer, length);
}

// Transmit string
HAL_StatusTypeDef UART_DMA_TransmitString(UART_DMA_Handle *huart_dma, const char *str) {
    return UART_DMA_Transmit(huart_dma, (const uint8_t*)str, strlen(str));
}

// Printf functionality
HAL_StatusTypeDef UART_DMA_Printf(UART_DMA_Handle *huart_dma, const char *format, ...) {
    char buffer[256];
    va_list args;

    va_start(args, format);
    int len = vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    if (len < 0) return HAL_ERROR;

    return UART_DMA_Transmit(huart_dma, (uint8_t*)buffer, len);
}

// TX complete callback
void UART_DMA_TxCompleteCallback(UART_DMA_Handle *huart_dma) {
    huart_dma->tx_busy = false;
}

// Check if transmission is busy
bool UART_DMA_IsTxBusy(UART_DMA_Handle *huart_dma) {
    return huart_dma->tx_busy;
}

// Log info message
void UART_LogInfo(UART_DMA_Handle *huart_dma, const char *message) {
    UART_DMA_Printf(huart_dma, "[INFO] %s\r\n", message);
}

// Log warning message
void UART_LogWarning(UART_DMA_Handle *huart_dma, const char *message) {
    UART_DMA_Printf(huart_dma, "[WARN] %s\r\n", message);
}

// Log error message
void UART_LogError(UART_DMA_Handle *huart_dma, const char *message) {
    UART_DMA_Printf(huart_dma, "[ERROR] %s\r\n", message);
}

// Log data with tag
void UART_LogData(UART_DMA_Handle *huart_dma, const char *tag, float value) {
    UART_DMA_Printf(huart_dma, "[DATA] %s: %.2f\r\n", tag, value);
}