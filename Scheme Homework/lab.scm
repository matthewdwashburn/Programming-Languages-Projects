;; Author: Matthew Washburn
;; Version: Spring 2026

;; EXERCISE 1: 
(car (cdr (cdr '(jane elizabeth mary kitty lydia))))
(car (car (cdr (cdr (car '(((jane) (elizabeth) (mary) (kitty) (lydia))))))))
(car (car (car (cdr (cdr '(jane (elizabeth) ((mary)) (((kitty))) ((((lydia))))))))))

;; EXERCISE 2:
(define sum
  (lambda (nums)
    (if(null? nums)
    0
    (+ (car nums) (sum (cdr nums))))
    ))
(sum '(5 5 1 1 2))

;; EXERCISE 3:
(define keep-first-n
  (lambda (count lst)
    (define lstLength
      (length lst))
    (if(and (>= count 0) (< count lstLength))
    (if(= count 0)
    '()
    (cons (car lst) (keep-first-n (- count 1) (cdr lst))))
    #f)))
(keep-first-n 3 '(a b c d e f g h i))