;; Auto-generated. Do not edit!


(when (boundp 'service_pkg::detect_char)
  (if (not (find-package "SERVICE_PKG"))
    (make-package "SERVICE_PKG"))
  (shadow 'detect_char (find-package "SERVICE_PKG")))
(unless (find-package "SERVICE_PKG::DETECT_CHAR")
  (make-package "SERVICE_PKG::DETECT_CHAR"))
(unless (find-package "SERVICE_PKG::DETECT_CHARREQUEST")
  (make-package "SERVICE_PKG::DETECT_CHARREQUEST"))
(unless (find-package "SERVICE_PKG::DETECT_CHARRESPONSE")
  (make-package "SERVICE_PKG::DETECT_CHARRESPONSE"))

(in-package "ROS")





(defclass service_pkg::detect_charRequest
  :super ros::object
  :slots (_detect_flag ))

(defmethod service_pkg::detect_charRequest
  (:init
   (&key
    ((:detect_flag __detect_flag) 0)
    )
   (send-super :init)
   (setq _detect_flag (round __detect_flag))
   self)
  (:detect_flag
   (&optional __detect_flag)
   (if __detect_flag (setq _detect_flag __detect_flag)) _detect_flag)
  (:serialization-length
   ()
   (+
    ;; int8 _detect_flag
    1
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; int8 _detect_flag
       (write-byte _detect_flag s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; int8 _detect_flag
     (setq _detect_flag (sys::peek buf ptr- :char)) (incf ptr- 1)
     (if (> _detect_flag 127) (setq _detect_flag (- _detect_flag 256)))
   ;;
   self)
  )

(defclass service_pkg::detect_charResponse
  :super ros::object
  :slots (_char_type ))

(defmethod service_pkg::detect_charResponse
  (:init
   (&key
    ((:char_type __char_type) "")
    )
   (send-super :init)
   (setq _char_type (string __char_type))
   self)
  (:char_type
   (&optional __char_type)
   (if __char_type (setq _char_type __char_type)) _char_type)
  (:serialization-length
   ()
   (+
    ;; string _char_type
    4 (length _char_type)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; string _char_type
       (write-long (length _char_type) s) (princ _char_type s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; string _char_type
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _char_type (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;;
   self)
  )

(defclass service_pkg::detect_char
  :super ros::object
  :slots ())

(setf (get service_pkg::detect_char :md5sum-) "e9276ce54c35aa7fb8c8f25d4d5d914c")
(setf (get service_pkg::detect_char :datatype-) "service_pkg/detect_char")
(setf (get service_pkg::detect_char :request) service_pkg::detect_charRequest)
(setf (get service_pkg::detect_char :response) service_pkg::detect_charResponse)

(defmethod service_pkg::detect_charRequest
  (:response () (instance service_pkg::detect_charResponse :init)))

(setf (get service_pkg::detect_charRequest :md5sum-) "e9276ce54c35aa7fb8c8f25d4d5d914c")
(setf (get service_pkg::detect_charRequest :datatype-) "service_pkg/detect_charRequest")
(setf (get service_pkg::detect_charRequest :definition-)
      "int8 detect_flag
---
string char_type
")

(setf (get service_pkg::detect_charResponse :md5sum-) "e9276ce54c35aa7fb8c8f25d4d5d914c")
(setf (get service_pkg::detect_charResponse :datatype-) "service_pkg/detect_charResponse")
(setf (get service_pkg::detect_charResponse :definition-)
      "int8 detect_flag
---
string char_type
")



(provide :service_pkg/detect_char "e9276ce54c35aa7fb8c8f25d4d5d914c")


