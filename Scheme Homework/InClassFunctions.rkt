(define range
  (lambda (i j)
    (if (> i j)
        '()
        (cons i
              (range (+ i 1) j)))))

(range 3 6)

(define list-ref
  (lambda (lst k)
    (if (null? lst)
        '()
        (if (= 0 k)
            (car lst)
            (list-ref (cdr lst) (- k 1))))))

(list-ref (range 3 6) 2)

(define length
  (lambda (lst)
    (if (null? lst)
        0
        (+ 1 (length (cdr lst))))))

(length (range 1 10))

(define append
  (lambda (lst1 lst2)
    (if (null? lst1)
        lst2
        (cons (car lst1)
              (append (cdr lst1) lst2)))))

(append (range 0 5) (range 6 10))

(define reverse
  (lambda (lst)
    (if (null? lst)
        '()
        (
         append
         (reverse (cdr lst))
         (list (car lst))
        ))))

(reverse (range 1 10))
        
             
    


       
            
    
        