#include "displacementService.h"

#include <cmath>
#include <iomanip>
#include <stdexcept>

DisplacementResult DisplacementService::calculateAndAnalyze(
    const Matrix& inverseMatrix,
    const std::vector<double>& b,
    double safetyLimit
) const {
    if (!inverseMatrix.isSquare()) {
        throw std::invalid_argument(
            "A matriz inversa deve ser quadrada para calcular os deslocamentos."
        );
    }

    if (inverseMatrix.getColumnCount() != b.size()) {
        throw std::invalid_argument(
            "O vetor b deve possuir a mesma dimensao da matriz inversa."
        );
    }

    if (!std::isfinite(safetyLimit) || safetyLimit <= 0.0) {
        throw std::invalid_argument(
            "O limite de seguranca (epsilon de dano) deve ser um numero positivo e finito."
        );
    }

    for (double value : b) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument(
                "O vetor b possui um valor nao finito."
            );
        }
    }

    std::vector<double> displacements = inverseMatrix.multiply(b);

    DisplacementResult result;
    result.displacements = displacements;
    result.safetyLimit = safetyLimit;
    result.hasPhysicalDamage = false;
    result.criticalCount = 0;
    result.items.reserve(displacements.size());

    for (size_t i = 0; i < displacements.size(); i++) {
        double absValue = std::abs(displacements[i]);
        bool exceeds = absValue > safetyLimit;

        if (exceeds) {
            result.hasPhysicalDamage = true;
            result.criticalCount++;
        }

        result.items.push_back({
            i,
            displacements[i],
            absValue,
            exceeds
        });
    }

    return result;
}

void DisplacementService::printReport(
    const DisplacementResult& result,
    const std::string& methodName,
    std::ostream& out
) const {
    std::ios_base::fmtflags originalFlags = out.flags();
    std::streamsize originalPrecision = out.precision();

    out << std::fixed << std::setprecision(8);

    if (!methodName.empty()) {
        out << "=== ANALISE DE DESLOCAMENTOS (" << methodName << ") ===\n";
    } else {
        out << "=== ANALISE DE DESLOCAMENTOS ===\n";
    }

    out << "Limite fisico de seguranca: " << result.safetyLimit << " cm\n\n";

    for (const auto& item : result.items) {
        out << "d" << (item.index + 1) << " = " << item.value << " cm"
            << " | |d" << (item.index + 1) << "| = " << item.absoluteValue << " cm"
            << " | Status: "
            << (item.exceedsLimit ? "CRITICO (ultrapassa o limite - risco de dano fisico)" : "SEGURO")
            << '\n';
    }

    out << '\n';
    if (result.hasPhysicalDamage) {
        out << "ALERTA: " << result.criticalCount
            << " deslocamento(s) ultrapassaram o limite de "
            << result.safetyLimit
            << " cm. Possiveis danos fisicos ao sistema!\n";
    } else {
        out << "Sistema seguro: nenhum deslocamento ultrapassou o limite de "
            << result.safetyLimit << " cm.\n";
    }

    out.flags(originalFlags);
    out.precision(originalPrecision);
}
