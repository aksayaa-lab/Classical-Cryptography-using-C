#include<stdio.h>
#include<string.h>
#include<stdlib.h>
char message[1000],result[1000];
FILE *fp;
void xorencryptdecrypt(){
    int choice,k,i,j,value;
    char temp[3];
    printf("1.Encryption\n");
    printf("2.Decryption\n");
    printf("Enter your choice:");
    scanf("%d",&choice);
    getchar();
    if(choice==1){
        printf("Enter message:");
        fgets(message,sizeof(message),stdin);
        message[strcspn(message,"\n")]='\0';
    }
    else if(choice==2){
        printf("Enter encrypted message (HEX):");
        fgets(message,sizeof(message),stdin);
        message[strcspn(message,"\n")]='\0';
    }
    else{
        printf("Invalid choice");
        return;
    }
    printf("Enter XOR key (0-255):");
    scanf("%d",&k);
    if(k<0 || k>255){
        printf("Invalid key");
        return;
    }
    if(choice==1){
        for(i=0;message[i]!='\0';i++){
            result[i]=message[i]^k;
        }
        result[i]='\0';
        printf("Encrypted message (HEX):");
        for(i=0;message[i]!='\0';i++){
            printf("%02X ",(unsigned char)result[i]);
        }
        printf("\n");
    }
    else{
        i=0;
        j=0;
        while(message[i]!='\0'){
            if(message[i]==' '){
                i++;
                continue;
            }
            temp[0]=message[i];
            temp[1]=message[i+1];
            temp[2]='\0';
            value=(int)strtol(temp,NULL,16);
            result[j]=(char)(value^k);
            i=i+2;
            j++;
        }
        result[j]='\0';
        printf("Decrypted message:");
        for(i=0;i<j;i++){
            printf("%c",result[i]);
        }
        printf("\n");
    }
    fp=fopen("results.txt","a");
    if(fp==NULL){
        printf("File cannot be opened");
        return;
    }
    if(choice==1){
        fprintf(fp,"XOR Encryption\nInput: %s\nOutput: ",message);
        for(i=0;message[i]!='\0';i++){
            fprintf(fp,"%02X ",(unsigned char)result[i]);
        }
        fprintf(fp,"\n\n");
    }
    else{
        fprintf(fp,"XOR Decryption\nInput: %s\nOutput: ",message);
        fwrite(result,1,j,fp);
        fprintf(fp,"\n\n");
    }
    fclose(fp);
}
void caserencrypt(){
    int key,i;
    printf("Enter message:");
    getchar();
    fgets(message,sizeof(message),stdin);
    message[strcspn(message,"\n")]='\0';
    printf("Enter Caesar key:");
    scanf("%d",&key);
    for(i=0;message[i]!='\0';i++){
        if(message[i]>='A' && message[i]<='Z'){
            result[i]=(message[i]-'A'+key)%26+'A';
        }
        else if(message[i]>='a' && message[i]<='z'){
            result[i]=(message[i]-'a'+key)%26+'a';
        }
        else{
            result[i]=message[i];
        }
    }
    result[i]='\0';
    printf("Encrypted message: %s\n",result);
    fp=fopen("results.txt","a");
    if(fp==NULL){
        printf("File cannot be opened");
        return;
    }
    fprintf(fp,"Caesar Encryption\nInput: %s\nOutput: %s\n\n",message,result);
    fclose(fp);
}

void caserdecrypt(){
    int key,i;
    printf("Enter encrypted message:");
    getchar();
    fgets(message,sizeof(message),stdin);
    message[strcspn(message,"\n")]='\0';
    printf("Enter Caesar key:");
    scanf("%d",&key);
    key=key%26;
    for(i=0;message[i]!='\0';i++){
        if(message[i]>='A' && message[i]<='Z'){
            result[i]=(message[i]-'A'-key+26)%26+'A';
        }
        else if(message[i]>='a' && message[i]<='z'){
            result[i]=(message[i]-'a'-key+26)%26+'a';
        }
        else{
            result[i]=message[i];
        }
    }
    result[i]='\0';
    printf("Decrypted message: %s\n",result);
    fp=fopen("results.txt","a");
    if(fp==NULL){
        printf("File cannot be opened");
        return;
    }
    fprintf(fp,"Caesar Decryption\nInput: %s\nOutput: %s\n\n",message,result);
    fclose(fp);
}
void substitutionencrypt(){
    char key[]="QWERTYUIOPASDFGHJKLZXCVBNM";
    int i;
    printf("Enter message:");
    getchar();
    fgets(message,sizeof(message),stdin);
    message[strcspn(message,"\n")]='\0';
    for(i=0;message[i]!='\0';i++){
        if(message[i]>='A' && message[i]<='Z'){
            result[i]=key[message[i]-'A'];
        }
        else if(message[i]>='a' && message[i]<='z'){
            result[i]=key[message[i]-'a']+32;
        }
        else{
            result[i]=message[i];
        }
    }
    result[i]='\0';
    printf("Encrypted message: %s\n",result);
    fp=fopen("results.txt","a");
    if(fp==NULL){
        printf("File cannot be opened");
        return;
    }
    fprintf(fp,"Substitution Encryption\nInput: %s\nOutput: %s\n\n",message,result);
    fclose(fp);
}
void substitutiondecrypt(){
    char key[]="QWERTYUIOPASDFGHJKLZXCVBNM";
    int i,j;
    printf("Enter encrypted message:");
    getchar();
    fgets(message,sizeof(message),stdin);
    message[strcspn(message,"\n")]='\0';
    for(i=0;message[i]!='\0';i++){
        if(message[i]>='A' && message[i]<='Z'){
            for(j=0;j<26;j++){
                if(message[i]==key[j]){
                    result[i]='A'+j;
                    break;
                }
            }
        }
        else if(message[i]>='a' && message[i]<='z'){
            for(j=0;j<26;j++){
                if(message[i]==key[j]+32){
                    result[i]='a'+j;
                    break;
                }
            }
        }
        else{
            result[i]=message[i];
        }
    }
    result[i]='\0';
    printf("Decrypted message: %s\n",result);
    fp=fopen("results.txt","a");
    if(fp==NULL){
        printf("File cannot be opened");
        return;
    }
    fprintf(fp,"Substitution Decryption\nInput: %s\nOutput: %s\n\n",message,result);
    fclose(fp);
}
void vignereencrypt(){
    int i,j=0;
    char key[100];
    printf("Enter message:");
    getchar();
    fgets(message,sizeof(message),stdin);
    message[strcspn(message,"\n")]='\0';
    printf("Enter keyword:");
    scanf("%s",key);
    for(i=0;message[i]!='\0';i++){
        if(message[i]>='A' && message[i]<='Z'){
            result[i]=(message[i]-'A'+(key[j%strlen(key)]-'A'))%26+'A';
            j++;
        }
        else if(message[i]>='a' && message[i]<='z'){
            result[i]=(message[i]-'a'+(key[j%strlen(key)]-'a'))%26+'a';
            j++;
        }
        else{
            result[i]=message[i];
        }
    }
    result[i]='\0';
    printf("Encrypted message: %s\n",result);
    fp=fopen("results.txt","a");
    if(fp==NULL){
        printf("File cannot be opened");
        return;
    }
    fprintf(fp,"Vigenere Encryption\nInput: %s\nKeyword: %s\nOutput: %s\n\n",message,key,result);
    fclose(fp);
}
void vigneredecrypt(){
    int i,j=0;
    char key[100];
    printf("Enter encrypted message:");
    getchar();
    fgets(message,sizeof(message),stdin);
    message[strcspn(message,"\n")]='\0';
    printf("Enter keyword:");
    scanf("%s",key);
    for(i=0;message[i]!='\0';i++){
        if(message[i]>='A' && message[i]<='Z'){
            result[i]=(message[i]-'A'-(key[j%strlen(key)]-'A')+26)%26+'A';
            j++;
        }
        else if(message[i]>='a' && message[i]<='z'){
            result[i]=(message[i]-'a'-(key[j%strlen(key)]-'a')+26)%26+'a';
            j++;
        }
        else{
            result[i]=message[i];
        }
    }
    result[i]='\0';
    printf("Decrypted message: %s\n",result);
    fp=fopen("results.txt","a");
    if(fp==NULL){
        printf("File cannot be opened");
        return;
    }
    fprintf(fp,"Vigenere Decryption\nInput: %s\nKeyword: %s\nOutput: %s\n\n",message,key,result);
    fclose(fp);
}
int main(){
    int choice;
    while(1){
        printf("\n------FILE ENCRYPTION------\n");
        printf("1.XOR Encryption/Decryption\n");
        printf("2.Caser Encryption\n");
        printf("3.Caser Decryption\n");
        printf("4.Substitution Encryption\n");
        printf("5.Substitution Decryption\n");
        printf("6.Vignere Encryption\n");
        printf("7.Vignere Decryption\n");
        printf("8.Exit\n");
        printf("Enter your choice:");
        scanf("%d",&choice);
        switch(choice){
        case 1:
            xorencryptdecrypt();
            break;
        case 2:
            caserencrypt();
            break;
        case 3:
            caserdecrypt();
            break;
        case 4:
            substitutionencrypt();
            break;
        case 5:
            substitutiondecrypt();
            break;
        case 6:
            vignereencrypt();
            break;
        case 7:
            vigneredecrypt();
            break;
        case 8:
            exit(0);
        default:
            printf("Invalid choice");
        }
    }
    return 0;
}
