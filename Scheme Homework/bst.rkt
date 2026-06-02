;; Author: Matthew Washburn
;; Version: Spring 2026

;; Return a null binary tree
(define null-binary-tree
  (lambda ()
    '()
    ))
(null-binary-tree)

;; Return the root of a node
(define entry
  (lambda (node)
    (if (null? node)
        '()
        (car node))))
(entry '(5 () ()))

;; Return the left subtree of a node
(define left
  (lambda (node)
    (if (null? node)
        '()
        (car (cdr node)))))

(left '(5 (6 () ()) (7 () ())))

;; Return the right subtree of a node
(define right
  (lambda (node)
    (if (null? node)
        '()
        (car (cdr (cdr node))))))

(right '(5 (6 () ()) (7 () ())))

;; Create a binary tree from inputed root, left subtree and right sub tree
(define make-binary-tree
  (lambda (element left-subtree right-subtree)
    (list element left-subtree right-subtree)))

(make-binary-tree 5 '(6 (3 () ()) ()) '(7 () ()))

;; Check if the object is a binary tree
(define binary-tree?
  (lambda (obj)
    (if (null? obj)
        #t
        (if (and (list? obj) (= 3 (length obj)) (integer? (car obj)) (binary-tree? (car (cdr obj))) (binary-tree? (car (cdr (cdr obj)))))
            #t
            #f
            ))))

(binary-tree? '(5 (6 () ()) (7 () ()) ))

;; Helper function to check if object is BST
(define helper-bst?
  (lambda (obj min max)
    (if(null? obj)
       #t
       (if (binary-tree? obj)
           (if (or (< (car obj) min) (> (car obj) max))
               #f
               (and (helper-bst? (car (cdr obj)) min (- (car obj) 1)) (helper-bst? (car (cdr (cdr obj))) (+ (car obj) 1) max)))
           #f))))

;; Check if object is BST
(define bst?
  (lambda (obj)
    (if (helper-bst? obj -inf.0 +inf.0)
        #t
        #f)))

(bst? '(5 (4 (3 () ()) ()) (7 () (8 () ()) )))

;; Check if object is a null binary tree
(define null-binary-tree?
  (lambda (obj)
    (if (null? obj)
        #t
        #f)))

(null-binary-tree? '())

;; Check if a integer is present within a BST
(define member?
  (lambda (v bst)
    (if(null? bst)
       #f
       (if (= v (car bst))
           #t
           (or (member? v (car (cdr bst))) (member? v (car (cdr (cdr bst)))))))))

(member? 8 '(5 (4 (3 () ()) ()) (7 () (8 () ()) )))

;; Print the preorder traversal of a BST
(define preorder
  (lambda (bst)
    (if (null? bst)
        '()
        (if (list? bst)
            (append (list (preorder (car bst))) (preorder (car (cdr bst))) (preorder (car (cdr (cdr bst)))) )
            bst)
        )))

(preorder '(1 (2 (4 () ()) (5 () ())) (3 (6 () ()) (7 () ()))))

;; Print the inorder traversal of a BST
(define inorder
  (lambda (bst)
    (if (null? bst)
        '()
        (if (list? bst)
            (append (inorder (car (cdr bst))) (list (inorder (car bst))) (inorder (car (cdr (cdr bst)))) )
            bst)
        )))

(inorder '(1 (2 (4 () ()) (5 () ())) (3 (6 () ()) (7 () ()))))

;; Print the postorder traversal of a BST
(define postorder
  (lambda (bst)
    (if (null? bst)
        '()
        (if (list? bst)
            (append (postorder (car (cdr bst))) (postorder (car (cdr (cdr bst)))) (list (postorder (car bst))))
            bst)
        )))

(postorder '(1 (2 (4 () ()) (5 () ())) (3 (6 () ()) (7 () ()))))

;; Insert an node v into a BST
(define insert
  (lambda (v bst)
    (if (null? bst)
        ;; Start to rebuild when you find where v should go
        (list v '() '())
        (if (= v (car bst))
            bst
            (if (< v (car bst))
                (list (car bst)
                      (insert v (car (cdr bst)))
                      (car (cdr (cdr bst))))
                (list (car bst)
                      (car (cdr bst))
                      (insert v (car (cdr (cdr bst)))))
                )))))

(insert 8 '(1 (2 (4 () ()) (5 () ())) (3 (6 () ()) (7 () ()))))
                    
            
        
        





    
    
    

    


             











        
        
              
