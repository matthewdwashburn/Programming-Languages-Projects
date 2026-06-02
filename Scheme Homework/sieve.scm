;;; AUTHOR: Matthew Washburn
;;; Version: Spring 2026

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

;; Returns an infinite lazy list that increments from the given integer
(define lazy-infinite-range
  (lambda (a)
    (cons a
          (lambda () (lazy-infinite-range (+ a 1))))))

;; Checks if a number can divide another number
(define not-divisible?
  (lambda (d n)
    (not (= (modulo n d) 0))))

;; Curried not divisible
(define not-divisible-by
  (lambda (d)
    (lambda (n)
      (not-divisible? d n))))

;; Takes a lazy list and sieves out multiples of the first element of the lazy list
(define sieve
  (lambda (llst)
    (let ((head (car llst))
          (tail ((cdr llst))))
          (cons head
                (lambda ()
                  (sieve
                   (lazy-filter
                    (not-divisible-by head)
                    tail)))))))

;; Computes a lazy list containing all prime numbers, starting at 2, using the Sieve of Eratosthenes
(define primes
  (lambda ()
  (sieve (lazy-infinite-range 2))))

;; Returns the first n elements of a lazy list
(define first-n
  (lambda (llst n)
    (if (null? llst)
        '()
        (if (<= n 0)
            '()
            (cons (car llst)
                  (first-n ((cdr llst)) (- n 1)))))))

;; Return the nth element of a lazy list
(define nth
  (lambda (llst n)
    (if (null? llst)
        #f
        (if (= n 1)
            (car llst)
            (nth ((cdr llst)) (- n 1))))))

                
(first-n (primes) 10)  
(nth (primes) 20)
(nth (primes) 1234) 
            
             
      
             