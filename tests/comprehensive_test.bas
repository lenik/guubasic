10 PRINT "GuuBasic Comprehensive Test Suite"
20 PRINT "================================="
30 PRINT ""
40 PRINT "Testing PRINT and LET keywords:"
50 LET X = 42
60 LET NAME = "GuuBasic"
70 PRINT "X =", X
80 PRINT "NAME =", NAME
90 PRINT ""
100 PRINT "Testing IF/THEN/ELSE:"
110 IF X > 40 THEN PRINT "X is greater than 40"
120 IF X < 40 THEN PRINT "X is less than 40" ELSE PRINT "X is not less than 40"
130 PRINT ""
140 PRINT "Testing FOR/NEXT loop:"
150 FOR I = 1 TO 3
160 PRINT "Loop iteration:", I
170 NEXT I
180 PRINT ""
190 PRINT "Testing GOTO:"
200 GOTO 250
210 PRINT "This line should be skipped"
220 GOTO 300
250 PRINT "Successfully jumped to line 250"
260 PRINT ""
270 PRINT "Testing GOSUB/RETURN:"
280 GOSUB 400
290 PRINT "Returned from subroutine"
300 PRINT ""
310 PRINT "Testing graphics mode:"
320 SCREEN 1
330 PRINT "Switched to graphics mode"
340 CLS
350 PSET (50,50),255
360 LINE (10,10)-(100,100),65535
370 SCREEN 0
380 PRINT "Back to text mode"
390 GOTO 500
400 PRINT "Inside subroutine"
410 RETURN
500 PRINT ""
510 PRINT "All tests completed successfully!"
520 END
