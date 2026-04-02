
(cl:in-package :asdf)

(defsystem "service_pkg-srv"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "detect_char" :depends-on ("_package_detect_char"))
    (:file "_package_detect_char" :depends-on ("_package"))
  ))