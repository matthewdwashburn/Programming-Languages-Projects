(define fact
  (lambda (n)
    (if (= n 0)
        1
        (* n (fact (- n 1))))))
(fact 10)

; result = 1
; while n > 0
;   result *= n;
;   n--;
; print(result);
(define fact-helper
  (lambda (n result)
    (if (= n 0)
        result
        (fact-helper (- n 1) (* result n)))))
(define fact-tail
  (lambda (n)
    (fact-helper n 1)))
(fact-tail 10)