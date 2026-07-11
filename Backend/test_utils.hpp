#pragma once

#include <iostream>
#include <string>

// ------------------------------------------------------------------
// Helper minimo de pruebas, sin librerias externas (no Catch2/GTest).
// Se justifica por simplicidad: el proyecto no necesita fixtures ni
// mocks complejos, solo un veredicto claro por caso.
// ------------------------------------------------------------------

inline int g_totalTests = 0;
inline int g_passedTests = 0;

// Registra un caso de prueba: imprime PASS/FAIL y lleva el conteo global.
inline void checkCase(const std::string& description, bool condition) {
    g_totalTests++;
    if (condition) {
        g_passedTests++;
        std::cout << "[PASS] " << description << "\n";
    } else {
        std::cout << "[FAIL] " << description << "\n";
    }
}

// Imprime el resumen final. Se llama una sola vez, al terminar todos
// los casos de un archivo de pruebas.
inline void printSummary(const std::string& suiteName) {
    std::cout << "\n=====================================================\n";
    std::cout << "Resumen [" << suiteName << "]: "
              << g_passedTests << " / " << g_totalTests << " casos superados\n";
    std::cout << "=====================================================\n";
}
