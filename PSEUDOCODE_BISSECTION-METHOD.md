INPUT: f, a, b, tolerance, max_iterations
OUTPUT: Root approximation

1.  IF f(a) \* f(b) ≥ 0 THEN
    PRINT "Error: f(a) and f(b) must have opposite signs"
    RETURN
    END IF
2.  FOR iteration = 1 TO max_iterations
    c = (a + b) / 2
    error = (b - a) / 2
        PRINT iteration, a, b, c, f(a), f(c), error

        IF f(c) == 0 OR error < tolerance THEN
            BREAK
        END IF

        IF f(c) * f(a) < 0 THEN
            b = c
        ELSE
            a = c
        END IF
    END FOR
3.  RETURN c
