package main

import "testing"

func TestEuclideanSteps(t *testing.T) {
	g, steps := euclideanSteps(48, 18)
	want := []euclideanStep{{2, 12}, {1, 6}, {2, 0}}
	if g != 6 || len(steps) != len(want) {
		t.Fatalf("euclideanSteps(48, 18) = %d, %v; want 6, %v", g, steps, want)
	}
	for i := range want {
		if steps[i] != want[i] {
			t.Errorf("step %d = %v; want %v", i, steps[i], want[i])
		}
	}
}

func TestGCD(t *testing.T) {
	tests := []struct {
		a, b int64
		want uint64
	}{
		{48, 18, 6},
		{-48, 18, 6},
		{0, -15, 15},
		{17, 13, 1},
		{-9223372036854775808, 0, 9223372036854775808},
	}
	for _, tt := range tests {
		if got := gcd(tt.a, tt.b); got != tt.want {
			t.Errorf("gcd(%d, %d) = %d; want %d", tt.a, tt.b, got, tt.want)
		}
	}
}

func TestModularInverse(t *testing.T) {
	tests := []struct {
		a, modulus int64
		want       string
	}{
		{3, 11, "4"},
		{-3, 11, "7"},
		{3, -11, "4"},
		{6, 9, ""},
		{3, 0, ""},
		{0, 7, ""},
		{3, 1, ""},
		{-9223372036854775808, 3, "1"},
		{3, -9223372036854775808, "3074457345618258603"},
	}
	for _, tt := range tests {
		got := modularInverse(tt.a, tt.modulus)
		if got == nil {
			if tt.want != "" {
				t.Errorf("modularInverse(%d, %d) = nil; want %s", tt.a, tt.modulus, tt.want)
			}
			continue
		}
		if got.String() != tt.want {
			t.Errorf("modularInverse(%d, %d) = %s; want %s", tt.a, tt.modulus, got, tt.want)
		}
	}
}
