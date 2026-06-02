;; Author: Matthew Washburn
;; Version: Spring 2026


;; Mult: example curried function
(define mult
  (lambda (a)
    (lambda (b)
      (* a b))))
((mult 23) 10)

;; Curry a 2-parameter function
(define curry2
  (lambda (f)
    (lambda (a)
      (lambda (b)
        (f a b)))))

(((curry2 +) 3) 5)

;; Uncurry a curried 2-parameter function
(define uncurry2
  (lambda (f)
    (lambda (a b)
      ((f a) b))))

((uncurry2 mult) 3 5)

;; Define mult with curry2
(define mult (curry2 *))
((mult 23) 10)

;; Takes two 1-paramater functions and return the composition of them
(define compose
  (lambda (f1 f2)
    (lambda (x)
      (f1 (f2 x)))))

;; Square: Example 1-parameter function
(define square
  (lambda (x)
    (* x x)))

((compose square square) 5)

;; Take a 1-paramater predicate and return a predicate that is the negation of the given predicate
(define negate
  (lambda (predicate)
    (lambda (x)
      (if (predicate x)
          #f
          #t))))

;; greaterthanfive: Example 1-parameter predicate
(define greaterthanfive
  (lambda (x)
    (> x 5)))

(greaterthanfive 6)
((negate greaterthanfive) 6)
  
  


