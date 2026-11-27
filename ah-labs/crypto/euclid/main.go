package main

import (
	"fmt"
	"math/big"
	"os"
)

func gcd(a, b int64) uint64 {
	result, _ := euclideanSteps(a, b)
	return result
}

type euclideanStep struct {
	q, p uint64 // x = q*y + p
}

func euclideanSteps(a, b int64) (uint64, []euclideanStep) {
	x, y := magnitude(a), magnitude(b)
	var steps []euclideanStep
	for y != 0 {
		q, p := x/y, x%y
		steps = append(steps, euclideanStep{q, p})
		x, y = y, p
	}
	return x, steps
}

func magnitude(n int64) uint64 {
	if n < 0 {
		return uint64(-(n + 1)) + 1
	}
	return uint64(n)
}

func modularInverse(a, modulus int64) *big.Int {
	g, steps := euclideanSteps(a, modulus)
	return inverseFromSteps(a, modulus, g, steps)
}

func inverseFromSteps(a, modulus int64, g uint64, steps []euclideanStep) *big.Int {
	m := new(big.Int).SetUint64(magnitude(modulus))
	if m.Cmp(big.NewInt(2)) < 0 || g != 1 {
		return nil
	}
	s, t := big.NewInt(1), big.NewInt(0)
	for i := len(steps) - 1; i >= 0; i-- {
		previous := new(big.Int).Sub(s, new(big.Int).Mul(new(big.Int).SetUint64(steps[i].q), t))
		s, t = t, previous
	}
	if a < 0 {
		s.Neg(s)
	}
	return s.Mod(s, m)
}

func main() {
	var a, b int64
	fmt.Print("Введите два целых числа: ")
	if _, err := fmt.Fscan(os.Stdin, &a, &b); err != nil {
		fmt.Fprintln(os.Stderr, "Ошибка: нужно ввести два целых числа:", err)
		os.Exit(1)
	}
	if a == 0 && b == 0 {
		fmt.Fprintln(os.Stderr, "Ошибка: НОД для двух нулей не определён")
		os.Exit(1)
	}
	g, steps := euclideanSteps(a, b)
	fmt.Println("НОД:", g)
	if inverse := inverseFromSteps(a, b, g, steps); inverse != nil {
		fmt.Printf("Обратное число для %d по модулю %d: %s\n", a, magnitude(b), inverse)
	} else {
		fmt.Println("Обратного числа для первого числа по модулю второго не существует")
	}
}
