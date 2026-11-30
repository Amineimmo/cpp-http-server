    int i = 0;
    //method
    while (i < s.size() && s[i] != ' '){ 
        req.method += s[i];
        i++;
    }
    
    i++;
    //path
    while (i < s.size() && s[i] != ' '){ 
        req.path += s[i];
        i++;
    }
    i++;
    //version
    while( i < s.size() && s[i] != '\r' ){ 
        req.version += s[i];
        i++;
    }
    i+=2;
    //headers
    while(true){
    if (i >= s.size()) {
        return false;
    }
    std::string type;
    std::string content;
    while(i < s.size() && s[i] != ':'){
        type += s[i];
        i++;
    }
    i++;
    while(i < s.size() && s[i] != '\r'){ 
        content += s[i];
        i++;
    }
    i+=2;
    req.headers[type] = content;
    if(i < s.size() && s[i] == '\r' && s[i+1] =='\n'  ){
        break;
    }
    }
    i+=2;
    //body
    while(i < s.size()){ 
        req.body += s[i];
        i++;
    }
    return true;
}

