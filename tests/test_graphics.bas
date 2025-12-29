10 PRINT "Testing graphics mode"
20 SCREEN 1
30 PRINT "Switched to graphics mode"
40 CLS
50 PRINT "Screen cleared"
60 PSET (100,100),255
70 PRINT "Pixel set at (100,100)"
80 LINE (0,0)-(200,200),65535
90 PRINT "Line drawn from (0,0) to (200,200)"
100 SCREEN 0
110 PRINT "Back to text mode"
120 END
