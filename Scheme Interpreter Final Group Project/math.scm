(define not
  (lambda (x)
    (if x
        #f
        #t)))

(not #f)

(define myGreater
  (lambda (x y)
    (if (<= x y)
        #f
        #t)))

(myGreater 5 4)

(define myEqual
  (lambda (x y)
    (if (<= x y)
        (if (<= y x)
            #t
            #f)
        #f)))

(myEqual 4 5)

(define myGreaterEq
  (lambda (x y)
    (if (myGreater x y)
        #t
        (if (myEqual x y)
            #t
            #f))))

(myGreaterEq 5 3)
(myGreaterEq 5 5)
(myGreaterEq 5 7)

(define myLess
  (lambda (x y)
    (if (<= x y)
        (if (not (myEqual x y))
            #t
            #f)
        #f)))

(myLess 5 3)
(myLess 5 5)
(myLess 5 7)

(define myEven?
  (lambda (x)
    (if (myEqual x 0)
        #t
        (if (myEqual x 1)
            #f
            (myEven? (- x 2))))))

(myEven? 11)

(define myOdd?
  (lambda (x)
    (if (myEqual x 1)
        #t
        (if (myEqual x 0)
            #f
            (myOdd? (- x 2))))))

(myOdd? 12)

(define myZero?
  (lambda (x)
    (myEqual x 0)))

(define myPositive?
  (lambda (x)
    (myGreater x 0)))

(define myNegative?
  (lambda (x)
    (myLess x 0)))

(define myMax
  (lambda (x y)
    (if (myGreater x y)
        x
        y)))

(define myMin
  (lambda (x y)
    (if (myGreater x y)
        y
        x)))

(define myAbs
  (lambda (x)
    (if (myNegative? x)
        (* x -1)
        x)))

(myAbs -7)

(define myModulo
  (lambda (x y)
    (if (myLess x y)
        x
        (myModulo (- x y) y))))

(myModulo 12 3)

(define myGcd
  (lambda (x y)
    (if (myEqual 0 (myModulo x y))
        y
        (myGcd y (myModulo x y)))))

(myGcd 48 18)

(define lcmHelper
  (lambda (x y curX curY)
    (if (myEqual curX curY)
        curX
        (if (myEqual curX (myMax curX curY))
            (lcmHelper x y curX (+ curY y))
            (lcmHelper x y (+ curX x) curY)))))

(define myLcm
  (lambda (x y)
    (lcmHelper x y x y)))

(myLcm 4 5)

(define floorHelp
  (lambda (x y)
    (if (myPositive? x)
        (if (<= y x)
            (if (<= x (+ y 1))
                y
                (floorHelp x (+ y 1)))
            0)
        (if (<= x y)
            (if (<= (- y 1) x)
                (- y 1)
                (floorHelp x (- y 1)))
            0))))

(define myFloor
  (lambda (x)
    (floorHelp x 0)))

(myFloor 3.2)

(define myCeiling
  (lambda(x)
    (+ (myFloor x) 1)))

(myCeiling 3)

(define myRound
  (lambda (x)
    (if (myLess (* (myFloor x) 2) (myFloor (* x 2)))
        (myCeiling x)
        (myFloor x))))

(myRound -4.3)
(myRound -4.6)

(define myTruncate
  (lambda (x)
    (if (myPositive? x)
        (myFloor x)
        (myCeiling x))))

(myTruncate 4.3)
(myTruncate -4.3)

(myFloor -4.5)