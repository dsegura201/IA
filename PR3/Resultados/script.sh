#!/bin/bash

# % Comparar distintas heuristicas
# 18 VS 19
# 15 VS 16
# % Comparar misma heuristica, P1 y P2
# 18 VS 18 (Solo uno)
# 19 VS 19 (Solo uno)
# 15 VS 15 (Solo uno)
# 16 VS 16 (Solo uno)
# % Comparar distintos metodos
# 8 VS 10
# 8 VS 12
# 10 VS 12
# 8 VS 15
# 15 VS 18

# Lista de comparaciones
comparaciones=(
  # "18 19"
  # "15 16"
  # "18 18"
  # # "19 19"   # Irina
  # "15 15"
  # "16 16"
  # "8 10"
  # "8 12"
  # "10 12"
  # "8 15"
  "18 15"
)

# Ejecutar los comandos según la comparación
for cmp in "${comparaciones[@]}"; do
  read -r x y <<< "$cmp"
  echo "Ejecutando: $x VS $y"

  # Comando 1 (siempre se ejecuta)
  ../ParchisGame --p1 AI "$x" id"$x" --p2 AI "$y" id"$y" --no-gui > "${x}vs${y}.ans"

  # Comando 2 (solo si X ≠ Y)
  if [ "$x" != "$y" ]; then
    echo "Ejecutando: $y VS $x"
    #../ParchisGame --p2 AI "$x" id"$x" --p1 AI "$y" id"$y" --no-gui > "${y}vs${x}.ans"
  fi
done
