; Auto-generated. Do not edit!


(cl:in-package service_pkg-srv)


;//! \htmlinclude detect_char-request.msg.html

(cl:defclass <detect_char-request> (roslisp-msg-protocol:ros-message)
  ((detect_flag
    :reader detect_flag
    :initarg :detect_flag
    :type cl:fixnum
    :initform 0))
)

(cl:defclass detect_char-request (<detect_char-request>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <detect_char-request>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'detect_char-request)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name service_pkg-srv:<detect_char-request> is deprecated: use service_pkg-srv:detect_char-request instead.")))

(cl:ensure-generic-function 'detect_flag-val :lambda-list '(m))
(cl:defmethod detect_flag-val ((m <detect_char-request>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader service_pkg-srv:detect_flag-val is deprecated.  Use service_pkg-srv:detect_flag instead.")
  (detect_flag m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <detect_char-request>) ostream)
  "Serializes a message object of type '<detect_char-request>"
  (cl:let* ((signed (cl:slot-value msg 'detect_flag)) (unsigned (cl:if (cl:< signed 0) (cl:+ signed 256) signed)))
    (cl:write-byte (cl:ldb (cl:byte 8 0) unsigned) ostream)
    )
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <detect_char-request>) istream)
  "Deserializes a message object of type '<detect_char-request>"
    (cl:let ((unsigned 0))
      (cl:setf (cl:ldb (cl:byte 8 0) unsigned) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'detect_flag) (cl:if (cl:< unsigned 128) unsigned (cl:- unsigned 256))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<detect_char-request>)))
  "Returns string type for a service object of type '<detect_char-request>"
  "service_pkg/detect_charRequest")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'detect_char-request)))
  "Returns string type for a service object of type 'detect_char-request"
  "service_pkg/detect_charRequest")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<detect_char-request>)))
  "Returns md5sum for a message object of type '<detect_char-request>"
  "e9276ce54c35aa7fb8c8f25d4d5d914c")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'detect_char-request)))
  "Returns md5sum for a message object of type 'detect_char-request"
  "e9276ce54c35aa7fb8c8f25d4d5d914c")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<detect_char-request>)))
  "Returns full string definition for message of type '<detect_char-request>"
  (cl:format cl:nil "int8 detect_flag~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'detect_char-request)))
  "Returns full string definition for message of type 'detect_char-request"
  (cl:format cl:nil "int8 detect_flag~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <detect_char-request>))
  (cl:+ 0
     1
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <detect_char-request>))
  "Converts a ROS message object to a list"
  (cl:list 'detect_char-request
    (cl:cons ':detect_flag (detect_flag msg))
))
;//! \htmlinclude detect_char-response.msg.html

(cl:defclass <detect_char-response> (roslisp-msg-protocol:ros-message)
  ((char_type
    :reader char_type
    :initarg :char_type
    :type cl:string
    :initform ""))
)

(cl:defclass detect_char-response (<detect_char-response>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <detect_char-response>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'detect_char-response)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name service_pkg-srv:<detect_char-response> is deprecated: use service_pkg-srv:detect_char-response instead.")))

(cl:ensure-generic-function 'char_type-val :lambda-list '(m))
(cl:defmethod char_type-val ((m <detect_char-response>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader service_pkg-srv:char_type-val is deprecated.  Use service_pkg-srv:char_type instead.")
  (char_type m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <detect_char-response>) ostream)
  "Serializes a message object of type '<detect_char-response>"
  (cl:let ((__ros_str_len (cl:length (cl:slot-value msg 'char_type))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_str_len) ostream))
  (cl:map cl:nil #'(cl:lambda (c) (cl:write-byte (cl:char-code c) ostream)) (cl:slot-value msg 'char_type))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <detect_char-response>) istream)
  "Deserializes a message object of type '<detect_char-response>"
    (cl:let ((__ros_str_len 0))
      (cl:setf (cl:ldb (cl:byte 8 0) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'char_type) (cl:make-string __ros_str_len))
      (cl:dotimes (__ros_str_idx __ros_str_len msg)
        (cl:setf (cl:char (cl:slot-value msg 'char_type) __ros_str_idx) (cl:code-char (cl:read-byte istream)))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<detect_char-response>)))
  "Returns string type for a service object of type '<detect_char-response>"
  "service_pkg/detect_charResponse")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'detect_char-response)))
  "Returns string type for a service object of type 'detect_char-response"
  "service_pkg/detect_charResponse")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<detect_char-response>)))
  "Returns md5sum for a message object of type '<detect_char-response>"
  "e9276ce54c35aa7fb8c8f25d4d5d914c")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'detect_char-response)))
  "Returns md5sum for a message object of type 'detect_char-response"
  "e9276ce54c35aa7fb8c8f25d4d5d914c")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<detect_char-response>)))
  "Returns full string definition for message of type '<detect_char-response>"
  (cl:format cl:nil "string char_type~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'detect_char-response)))
  "Returns full string definition for message of type 'detect_char-response"
  (cl:format cl:nil "string char_type~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <detect_char-response>))
  (cl:+ 0
     4 (cl:length (cl:slot-value msg 'char_type))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <detect_char-response>))
  "Converts a ROS message object to a list"
  (cl:list 'detect_char-response
    (cl:cons ':char_type (char_type msg))
))
(cl:defmethod roslisp-msg-protocol:service-request-type ((msg (cl:eql 'detect_char)))
  'detect_char-request)
(cl:defmethod roslisp-msg-protocol:service-response-type ((msg (cl:eql 'detect_char)))
  'detect_char-response)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'detect_char)))
  "Returns string type for a service object of type '<detect_char>"
  "service_pkg/detect_char")