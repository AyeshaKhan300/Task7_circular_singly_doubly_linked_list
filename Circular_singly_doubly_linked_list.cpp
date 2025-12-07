#include <iostream>
using namespace std;

struct Track{
    int trackID;
    string trackName;
    string artist;
    float duration;
    Track* next;
};

class circular_singly{
public:
    Track* head;
    circular_singly() {
        head = NULL;
    }
    // Insert at beginning
    void insertAtBeginning(int id, string name, string art, float dur){
        Track* n=new Track{id, name, art, dur, NULL};
        if(head==NULL){
            head=n;
            n->next=head;
        }
		else{
            Track* temp=head;
            while(temp->next!=head)
                temp=temp->next;
            n->next=head;
            temp->next=n;
            head=n;
        }
    }
    // Insert at end
    void insertAtEnd(int id, string name, string art, float dur){
        Track* n=new Track{id, name, art, dur, NULL};
        if(head==NULL){
            head=n;
            n->next=head;
        }
		else{
            Track* temp=head;
            while(temp->next!=head)
                temp=temp->next;
            temp->next=n;
            n->next=head;
        }
    }
    // Insert at specific position
    void insertAtPosition(int pos, int id, string name, string art, float dur) {
        if(pos==1){
            insertAtBeginning(id, name, art, dur);
            return;
        }
        Track* n=new Track{id, name, art, dur, NULL};
        Track* temp=head;
        for(int i=1;i<pos-1;i++){
            if(temp->next==head){
                cout<<"Position out of range!\n";
                return;
            }
            temp=temp->next;
        }
        n->next=temp->next;
        temp->next=n;
    }
    // Delete first node
    void deleteFirst(){
        if(head==NULL){
            cout<<"Playlist empty.\n";
            return;
        }
        if(head->next==head){ 
            delete head;
            head=NULL;
            return;
        }
        Track* temp=head;
        Track* last=head;

        while(last->next!=head){
        	last=last->next;
            head=head->next;
            last->next=head;
		}
        delete temp;
    }
    // Delete last
    void deleteLast(){
        if(head==NULL){
            cout<<"Playlist empty.\n";
            return;
        }
        if(head->next==head){
        	delete head;
        	head=NULL;
        	return;
		}
        Track* temp=head;
        Track* prev=NULL;
        while(temp->next!=head){
            prev=temp;
            temp=temp->next;
        }
        prev->next=head;
        delete temp;
    }
    // Delete by ID
    void deleteByID(int id){
        if(head==NULL){
            cout<<"Playlist empty.\n";
            return;
        }
        if(head->trackID==id){
            deleteFirst();
            return;
        }
        Track* temp=head;
        Track* prev=NULL;
        while(temp->next!=head && temp->trackID!=id){
            prev=temp;
            temp=temp->next;
        }
        if(temp->trackID==id){
            prev->next=temp->next;
            delete temp;
        }
		else {
            cout<<"Track not found.\n";
        }
    }
    // Display songs
    void display(){
        if(head==NULL){
            cout<<"Playlist empty.\n";
            return;
        }
        Track* temp=head;
        cout<<"\n--- Simple Playlist (CSLL) ---\n";
        do {
            cout<<"ID: "<<temp->trackID
                 <<", Name: "<<temp->trackName
                 <<", Artist: "<<temp->artist
                 <<", Duration: "<<temp->duration<<" mins\n";
            temp=temp->next;
        }
		while(temp!=head);
    }
};
struct DTrack {
    int id;
    string title;
    string artist;
    string album;
    float duration;
    DTrack* next;
    DTrack* prev;
};

class circular_doubly{
public:
    DTrack* head;
    circular_doubly(){
        head=NULL;
    }
    // Insert at beginning
    void insertAtBeginning(int id, string t, string art, string alb, float dur){
        DTrack* n = new DTrack{id, t, art, alb, dur, NULL, NULL};
        if(head==NULL){
            head=n;
            n->next=head;
            n->prev=head;
        }
		else{
            DTrack* last=head->prev;
            n->next=head;
            n->prev=last;
            last->next=n;
            head->prev=n;
            head=n;
        }
    }
    // Insert at end
    void insertAtEnd(int id, string t, string art, string alb, float dur){
        DTrack* n=new DTrack{id, t, art, alb, dur, NULL, NULL};
        if(head==NULL){
            head=n;
            n->next=head;
            n->prev=head;
        }
		else{
            DTrack* last=head->prev;
            last->next=n;
            n->prev=last;
            n->next=head;
            head->prev=n;
        }
    }
    // Insert at position
    void insertAtPosition(int pos, int id, string t, string art, string alb, float dur){
        if(pos==1){
            insertAtBeginning(id, t, art, alb, dur);
            return;
        }
        DTrack* temp=head;
        DTrack* n=new DTrack{id, t, art, alb, dur, NULL, NULL};
        for(int i=1;i<pos-1;i++){
            temp=temp->next;
            if(temp==head){
                cout<<"Position out of range!\n";
                return;
            }
        }
        n->next=temp->next;
        n->prev=temp;
        temp->next->prev=n;
        temp->next=n;
    }
    // Delete first
    void deleteFirst(){
        if(head==NULL){
            cout<<"Playlist empty.\n";
            return;
        }
        if(head->next==head){
            delete head;
            head=NULL;
            return;
        }
        DTrack* last=head->prev;
        DTrack* temp=head;
        head=head->next;
        head->prev=last;
        last->next=head;
        delete temp;
    }
    // Delete last
    void deleteLast(){
        if(head==NULL){
            cout<<"Playlist empty.\n";
            return;
        }
        if(head->next=head){
        	delete head;
        	head=NULL;
        	return;
		}
        DTrack* last=head->prev;
        DTrack* second=last->prev;
        second->next=head;
        head->prev=second;
        delete last;
    }
    // Delete by position
    void deleteByPosition(int pos){
        if(head==NULL){
            cout<<"Playlist empty.\n";
            return;
        }
        if(pos==1){
            deleteFirst();
            return;
        }
        DTrack* temp=head;
        for(int i=1;i<pos;i++){
            temp=temp->next;
            if(temp==head){
                cout<<"Position out of range!\n";
                return;
            }
        }
        temp->prev->next=temp->next;
        temp->next->prev=temp->prev;
        delete temp;
    }
    // Display forward
    void displayForward(){
        if(head==NULL){
            cout<<"Playlist empty.\n";
            return;
        }
        DTrack* temp=head;
        cout<<"\n--- Premium Playlist (Forward) ---\n";
        do {
            cout<<temp->id<<" - "<<temp->title 
                 <<" ("<<temp->artist<<", "<<temp->album 
                 <<") "<<temp->duration<<" mins\n";
            temp=temp->next;
        }while(temp!=head);
    }
    // Display backward
    void displayBackward(){
        if(head==NULL){
            cout<<"Playlist empty.\n";
            return;
        }
        DTrack* temp=head->prev;
        cout<<"\n--- Premium Playlist (Reverse) ---\n";
        do {
            cout<<temp->id<<" - "<<temp->title 
                 <<" ("<<temp->artist<<", "<<temp->album 
                 <<") "<<temp->duration<<" mins\n";
            temp=temp->prev;
        }while(temp!=head->prev);
    }
    // Play next
    void playNext(DTrack* &current){
        current=current->next;
        cout<<"Now playing: "<<current->title<<endl;
    }
    // Play previous
    void playPrev(DTrack* &current){
        current=current->prev;
        cout<<"Now playing: "<<current->title<<endl;
    }
};
int main() {
    circular_singly simple;

    simple.insertAtBeginning(1, "Song A", "Artist X", 3.5);
    simple.insertAtEnd(2, "Song B", "Artist Y", 4.0);
    simple.insertAtEnd(3, "Song C", "Artist Z", 5.2);

    simple.display();

    simple.insertAtPosition(2, 10, "Inserted Song", "Artist M", 4.1);
    simple.display();

    simple.deleteFirst();
    simple.display();

    simple.deleteLast();
    simple.display();

    simple.deleteByID(2);
    simple.display();
    
    circular_doubly premium;

    premium.insertAtBeginning(1, "Track one", "Singer A", "Album A", 3.8);
    premium.insertAtEnd(2, "Track two", "Singer B", "Album B", 4.2);
    premium.insertAtEnd(3, "Track three", "Singer C", "Album C", 5.0);
    
    premium.displayForward();
    premium.displayBackward();
    // Navigation
    DTrack* current = premium.head; 
    
    premium.playNext(current);
    premium.playNext(current);
    premium.playPrev(current);

    return 0;
}
