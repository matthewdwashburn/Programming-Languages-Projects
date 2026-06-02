(define l (quote (1 2 3 a b)))

(define caar
  (lambda (lst)
    (car (car lst))))

(define cadr
  (lambda (lst)
    (car (cdr lst))))

(cadr (quote ((1 2) (3 4) (5 6) (7 8))))

(define cddddr
  (lambda (lst)
    (cdr (cdr (cdr (cdr lst))))))

(define length
  (lambda (lst)
    (if (null? lst)
        0
        (+ 1 (length (cdr lst))))))

(length l)

(define reverse
  (lambda (lst)
    (if (null? lst)
        (quote ())
        (append (reverse (cdr lst)) (list (car lst))))))

(reverse l)

(define list
  (lambda args
    (if (null? args)
        (quote ())
        (cons (car args) (apply list (cdr args))))))

(list 1 2 3)

(define list?
  (lambda (lst)
    (if (null? lst)
        #t
        (if (pair? lst)
            (list? (cdr lst))
            #f))))

(list? (list 1 2 3))
(list? (cons 1 2))

(define list-ref
  (lambda (lst x)
    (if (= x 0)
        (car lst)
        (list-ref (cdr lst) (- x 1)))))

(define list-tail
  (lambda (lst x)
    (if (= x 0)
        lst
        (list-tail (cdr lst) (- x 1)))))

(list-ref l 1)
(list-tail l 1)

(define member
  (lambda (x lst)
    (if (null? lst)
        #f
        (if (equal? x (car lst))
            lst
            (member x (cdr lst))))))

(member (quote a) (quote (1 2 3 a b c)))

(define assq
  (lambda (x lst)
    (if (null? lst)
        #f
        (if (equal? x (caar lst))
            (car lst)
            (assq x (cdr lst))))))
    
(assq 2 (quote ((0 a) (1 b) (2 c) (3 d))))

(define append
  (lambda (lst1 lst2)
    (if (null? lst1)
        lst2
        (cons (car lst1) (append (cdr lst1) lst2)))))

(append (quote (a b)) (quote (c d)))

(define map
  (lambda (fxn lst)
    (if (null? lst)
        (quote ())
        (cons (fxn (car lst)) (map fxn (cdr lst))))))

(map (lambda (x) (* x x)) (quote (1 2 3)))

(define myOdd?
  (lambda (x)
    (if (= x 1)
        #t
        (if (= x 0)
            #f
            (myOdd? (- x 2))))))

(define filter
  (lambda (fxn lst)
    (if (null? lst)
        (quote ())
        (if (fxn (car lst))
            (cons (car lst) (filter fxn (cdr lst)))
            (filter fxn (cdr lst))))))

(filter myOdd? (quote (1 2 3)))

(define foldl
  (lambda (fxn start lst)
    (if (null? lst)
        start
        (foldl fxn (fxn (car lst) start) (cdr lst)))))

(foldl cons (quote ()) (quote (1 2 3)))

(define foldr
  (lambda (fxn start lst)
    (if (null? lst)
        start
        (fxn (car lst) (foldr fxn start (cdr lst))))))

(foldr cons (quote ()) (quote (1 2 3)))