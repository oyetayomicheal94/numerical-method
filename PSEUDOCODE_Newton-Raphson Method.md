INPUT: f, df, x0, tolerance, max_iterations
OUTPUT: Root approximation

1.  x = x0
2.  FOR iteration = 1 TO max_iterations
    fx = f(x)
    dfx = df(x)
        IF dfx == 0 THEN
            PRINT "Error: Derivative is zero"
            RETURN
        END IF

        x_new = x - fx / dfx
        error = |x_new - x|

        PRINT iteration, x, fx, dfx, error

        IF error < tolerance THEN
            BREAK
        END IF

        x = x_new
    END FOR
3.  RETURN x
