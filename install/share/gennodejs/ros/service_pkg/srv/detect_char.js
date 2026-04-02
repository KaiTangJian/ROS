// Auto-generated. Do not edit!

// (in-package service_pkg.srv)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;

//-----------------------------------------------------------


//-----------------------------------------------------------

class detect_charRequest {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.detect_flag = null;
    }
    else {
      if (initObj.hasOwnProperty('detect_flag')) {
        this.detect_flag = initObj.detect_flag
      }
      else {
        this.detect_flag = 0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type detect_charRequest
    // Serialize message field [detect_flag]
    bufferOffset = _serializer.int8(obj.detect_flag, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type detect_charRequest
    let len;
    let data = new detect_charRequest(null);
    // Deserialize message field [detect_flag]
    data.detect_flag = _deserializer.int8(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    return 1;
  }

  static datatype() {
    // Returns string type for a service object
    return 'service_pkg/detect_charRequest';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return 'ba763f5da4d6b70e0e72c0018b124898';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    int8 detect_flag
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new detect_charRequest(null);
    if (msg.detect_flag !== undefined) {
      resolved.detect_flag = msg.detect_flag;
    }
    else {
      resolved.detect_flag = 0
    }

    return resolved;
    }
};

class detect_charResponse {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.char_type = null;
    }
    else {
      if (initObj.hasOwnProperty('char_type')) {
        this.char_type = initObj.char_type
      }
      else {
        this.char_type = '';
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type detect_charResponse
    // Serialize message field [char_type]
    bufferOffset = _serializer.string(obj.char_type, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type detect_charResponse
    let len;
    let data = new detect_charResponse(null);
    // Deserialize message field [char_type]
    data.char_type = _deserializer.string(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += _getByteLength(object.char_type);
    return length + 4;
  }

  static datatype() {
    // Returns string type for a service object
    return 'service_pkg/detect_charResponse';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return 'b1b3c500de5568465685c950aac080d7';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    string char_type
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new detect_charResponse(null);
    if (msg.char_type !== undefined) {
      resolved.char_type = msg.char_type;
    }
    else {
      resolved.char_type = ''
    }

    return resolved;
    }
};

module.exports = {
  Request: detect_charRequest,
  Response: detect_charResponse,
  md5sum() { return 'e9276ce54c35aa7fb8c8f25d4d5d914c'; },
  datatype() { return 'service_pkg/detect_char'; }
};
