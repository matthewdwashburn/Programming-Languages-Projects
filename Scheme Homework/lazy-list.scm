;; Author: Matthew Washburn
;; Version: Spring 2026

 ;; return a Scheme list from range a to b
(define range
  (lambda (a b)
    (if (> a b)
        '()
        (cons a
              (range (+ a 1) b)))))

;; return a lazy list from range a to b
(define lazy-range
  (lambda (a b)
    (if (> a b)
        '()
        (cons a
              (lambda () (lazy-range (+ a 1) b))))))

;; Returns an infinite lazy list that increments from the given integer
(define lazy-infinite-range
  (lambda (a)
    (cons a
          (lambda () (lazy-infinite-range (+ a 1))))))
  
(define result (lazy-infinite-range 10))
(car result)
((cdr result))
(define result2 ((cdr result)))
((cdr result2))

;; Returns the first n elements of a lazy list
(define first-n
  (lambda (llst n)
    (if (null? llst)
        '()
        (if (<= n 0)
            '()
            (cons (car llst)
                  (first-n ((cdr llst)) (- n 1)))))))

(first-n (lazy-range 10 20) 4)
(first-n (lazy-range 10 20) 13)

;; Return the nth element of a lazy list
(define nth
  (lambda (llst n)
    (if (null? llst)
        #f
        (if (= n 1)
            (car llst)
            (nth ((cdr llst)) (- n 1))))))

(nth (lazy-range 10 20) 4)

;; Returns the coordinate-wise sum of the two given lazy lists as a single lazy list. 
(define lazy-add
  (lambda (llst1 llst2)
    (if (and (null? llst1) (null? llst2))
        '()
        (cons (+ (if (null? llst1)
                     0
                     (car llst1))
                 (if (null? llst2)
                     0
                     (car llst2))) (lambda () (lazy-add (if(null? llst1)
                                                           '()
                                                           ((cdr llst1)))
                                                        (if(null? llst2)
                                                           '()
                                                           ((cdr llst2)))))))))

(define result (lazy-add (lazy-range 1 5) (lazy-range 6 10)))
(car result)
(define result2 ((cdr result)))
(car result2)
(define result3 ((cdr result2)))
(car result3)
(define result4 ((cdr result3)))
(car result4)
(define result5 ((cdr result4)))
(car result5)

;; Returns a lazy list containing only the elements from llst where (predicate element) returns true, in the same order.
(define lazy-filter
  (lambda (predicate llst)
    (if (null? llst)
        '()
        ;; If the element matches the predicate add it to the list
        (if (predicate (car llst))
        (cons (car llst) (lambda () (lazy-filter predicate ((cdr llst)))))
        ;; The element does not match the predicate, don't add it to the list and keep searching
        (lazy-filter predicate ((cdr llst)))))))

(define result (lazy-filter (lambda (x) (= (modulo x 2) 0)) (lazy-infinite-range 1)))
(car result)
(define result2 ((cdr result)))
(car result2)
(define result3 ((cdr result2)))
(car result3)
(define result4 ((cdr result3)))
(car result4)
(define result5 ((cdr result4)))
(car result5)

            
                       



